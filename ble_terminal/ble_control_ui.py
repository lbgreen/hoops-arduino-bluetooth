#!/usr/bin/env python3
"""Local BLE control window for the Hoops tilt servo.

Hoops 기울기 서보를 위한 로컬 BLE 제어 창입니다.
"""

import asyncio
from datetime import datetime
import queue
import threading
import tkinter as tk
from tkinter import ttk

from bleak import BleakClient, BleakScanner


PRESETS = (("A", 45), ("B", 67), ("C", 90), ("D", 112), ("E", 135))


class BleLink:
    def __init__(self, events):
        self.events = events
        self.loop = asyncio.new_event_loop()
        self.thread = threading.Thread(target=self._run, daemon=True)
        self.thread.start()
        self.devices = {}
        self.client = None
        self.uart = None
        self.buffer = bytearray()
        self.replies = asyncio.Queue()

    def _run(self):
        asyncio.set_event_loop(self.loop)
        self.loop.run_forever()

    def submit(self, action, coroutine):
        future = asyncio.run_coroutine_threadsafe(coroutine, self.loop)

        def report(done):
            try:
                self.events.put(("done", action, done.result(), None))
            except Exception as exc:
                self.events.put(("done", action, None, str(exc)))

        future.add_done_callback(report)

    async def scan(self):
        found = await BleakScanner.discover(timeout=10.0, return_adv=True)
        entries = []
        for device, advertisement in found.values():
            services = [service.lower() for service in advertisement.service_uuids]
            likely = any("ffe0" in service for service in services)
            name = advertisement.local_name or device.name or "(unnamed)"
            if likely:
                entries.append((device, name, advertisement.rssi, likely))
        entries.sort(key=lambda item: -item[2])
        self.devices = {device.address: device for device, _, _, _ in entries}
        return [(name, device.address, rssi) for device, name, rssi, _ in entries]

    def _on_disconnect(self, _client):
        self.events.put(("disconnected", None, None, None))

    def _on_notification(self, _characteristic, data):
        for value in data:
            if value == 0 or value == 13:
                continue
            if value == 10:
                reply = self.buffer.decode("utf-8", errors="replace").strip()
                self.buffer.clear()
                if reply:
                    self.replies.put_nowait(reply)
                    self.events.put(("reply", None, reply, None))
            elif len(self.buffer) < 256:
                self.buffer.append(value)
            else:
                self.buffer.clear()

    async def _send_and_wait(self, command):
        if self.client is None or not self.client.is_connected or self.uart is None:
            raise ConnectionError("BLE is not connected")
        while not self.replies.empty():
            self.replies.get_nowait()
        await self.client.write_gatt_char(
            self.uart,
            (command + "\n").encode("ascii"),
            response="write" in self.uart.properties,
        )
        try:
            return await asyncio.wait_for(self.replies.get(), timeout=4.0)
        except asyncio.TimeoutError as exc:
            raise TimeoutError("No Arduino reply; check D10, D11, divider, and grounds") from exc

    async def connect(self, address):
        device = self.devices.get(address)
        if device is None:
            raise ValueError("Select a device from the scan first")
        await self.disconnect()
        self.buffer.clear()
        self.client = BleakClient(
            device, timeout=20.0, disconnected_callback=self._on_disconnect
        )
        try:
            await self.client.connect()
            self.uart = next(
                (
                    characteristic
                    for service in self.client.services
                    for characteristic in service.characteristics
                    if characteristic.uuid.lower().startswith("0000ffe1-")
                    and "notify" in characteristic.properties
                    and (
                        "write" in characteristic.properties
                        or "write-without-response" in characteristic.properties
                    )
                ),
                None,
            )
            if self.uart is None:
                raise RuntimeError("FFE1 UART characteristic was not found")
            await self.client.start_notify(self.uart, self._on_notification)
            reply = await self._send_and_wait("?")
            if not (reply.startswith("Ready: send C or A90") or reply.startswith("Target A")):
                raise RuntimeError(f"Unexpected Arduino reply: {reply}")
            return reply
        except Exception:
            await self.disconnect()
            raise

    async def command(self, command):
        if command not in {"A", "B", "C", "D", "E", "S", "?"}:
            if not command.startswith("A") or not command[1:].isdigit():
                raise ValueError("Invalid command")
            if not 45 <= int(command[1:]) <= 135:
                raise ValueError("Allowed angle range: 45–135°")
        return await self._send_and_wait(command)

    async def disconnect(self):
        if self.client is not None:
            try:
                if self.client.is_connected:
                    await self.client.disconnect()
            finally:
                self.client = None
                self.uart = None


class ControlWindow:
    def __init__(self):
        self.root = tk.Tk()
        self.root.title("Hoops · BLE tilt control")
        self.root.geometry("650x580")
        self.root.minsize(570, 510)
        self.events = queue.Queue()
        self.link = BleLink(self.events)
        self.devices = []
        self.connected = False
        self.centered = False
        self.busy = False
        self.status = tk.StringVar(value="Scanning for the Hoops BLE module…")
        self.angle = tk.DoubleVar(value=90)

        frame = ttk.Frame(self.root, padding=18)
        frame.pack(fill="both", expand=True)
        ttk.Label(frame, text="Hoops · tilt servo", font=("Helvetica", 20, "bold")).pack(anchor="w")
        ttk.Label(frame, text="180° servo on D9 · shooting motor not controlled").pack(anchor="w", pady=(0, 14))

        connection = ttk.LabelFrame(frame, text="Bluetooth", padding=10)
        connection.pack(fill="x")
        self.device_list = tk.Listbox(connection, height=3, exportselection=False)
        self.device_list.pack(fill="x")
        actions = ttk.Frame(connection)
        actions.pack(anchor="w", pady=(8, 0))
        self.scan_button = ttk.Button(actions, text="Scan", command=self.scan)
        self.scan_button.pack(side="left", padx=(0, 8))
        self.connect_button = ttk.Button(actions, text="Connect", command=self.connect)
        self.connect_button.pack(side="left", padx=(0, 8))
        self.disconnect_button = ttk.Button(actions, text="Disconnect", command=self.disconnect)
        self.disconnect_button.pack(side="left")
        ttk.Label(frame, textvariable=self.status, wraplength=590).pack(anchor="w", pady=(10, 10))

        controls = ttk.LabelFrame(frame, text="Tilt positions · nominal angles", padding=10)
        controls.pack(fill="x")
        preset_row = ttk.Frame(controls)
        preset_row.pack(fill="x")
        self.preset_buttons = {}
        for letter, angle in PRESETS:
            button = ttk.Button(
                preset_row,
                text=f"{letter} · {angle}°",
                command=lambda command=letter: self.send(command),
            )
            button.pack(side="left", expand=True, fill="x", padx=3)
            self.preset_buttons[letter] = button

        custom = ttk.Frame(controls)
        custom.pack(fill="x", pady=(12, 0))
        self.slider = ttk.Scale(custom, from_=45, to=135, variable=self.angle)
        self.slider.pack(side="left", fill="x", expand=True, padx=(0, 10))
        self.angle_label = ttk.Label(custom, text="90°", width=5)
        self.angle_label.pack(side="left")
        self.angle.trace_add("write", self._show_angle)
        self.set_button = ttk.Button(custom, text="Set angle", command=self.send_angle)
        self.set_button.pack(side="left", padx=(8, 0))

        secondary = ttk.Frame(controls)
        secondary.pack(anchor="w", pady=(12, 0))
        self.stop_button = ttk.Button(secondary, text="Stop / hold", command=lambda: self.send("S"))
        self.stop_button.pack(side="left", padx=(0, 8))
        self.status_button = ttk.Button(secondary, text="Read status", command=lambda: self.send("?"))
        self.status_button.pack(side="left")
        ttk.Label(
            frame,
            text="No movement is sent when this window opens. First use C to center; check clearance before powering the tilt servo.",
            wraplength=590,
        ).pack(anchor="w", pady=(12, 6))

        log_frame = ttk.LabelFrame(frame, text="Messages", padding=8)
        log_frame.pack(fill="both", expand=True)
        self.log = tk.Text(log_frame, height=7, state="disabled", wrap="word")
        self.log.pack(fill="both", expand=True)
        self._update_buttons()
        self.root.after(100, self._pump)
        self.root.after(200, self.scan)
        self.root.protocol("WM_DELETE_WINDOW", self.close)

    def _show_angle(self, *_args):
        self.angle_label.configure(text=f"{round(self.angle.get())}°")

    def _log(self, message):
        print(f"Hoops UI: {message}", flush=True)
        self.log.configure(state="normal")
        self.log.insert("end", f"{datetime.now():%H:%M:%S}  {message}\n")
        self.log.see("end")
        self.log.configure(state="disabled")

    def _update_buttons(self):
        idle = not self.busy
        self.scan_button.configure(state="normal" if idle and not self.connected else "disabled")
        self.connect_button.configure(state="normal" if idle and not self.connected and self.devices else "disabled")
        self.disconnect_button.configure(state="normal" if idle and self.connected else "disabled")
        for letter, button in self.preset_buttons.items():
            enabled = idle and self.connected and (letter == "C" or self.centered)
            button.configure(state="normal" if enabled else "disabled")
        self.slider.configure(state="normal" if idle and self.connected and self.centered else "disabled")
        self.set_button.configure(state="normal" if idle and self.connected and self.centered else "disabled")
        self.stop_button.configure(state="normal" if idle and self.connected else "disabled")
        self.status_button.configure(state="normal" if idle and self.connected else "disabled")

    def _start(self, action, coroutine):
        if self.busy:
            coroutine.close()
            return
        self.busy = True
        self.status.set(f"{action.capitalize()}…")
        self._update_buttons()
        self.link.submit(action, coroutine)

    def scan(self):
        if self.connected:
            return
        self._start("scan", self.link.scan())

    def connect(self):
        selection = self.device_list.curselection()
        if not selection:
            self.status.set("Select the Hoops BLE module first")
            return
        address = self.devices[selection[0]][1]
        self._start("connect", self.link.connect(address))

    def disconnect(self):
        self._start("disconnect", self.link.disconnect())

    def send(self, command):
        if not self.connected:
            return
        self._log(f"→ {command}")
        self._start(f"command:{command}", self.link.command(command))

    def send_angle(self):
        self.send(f"A{round(self.angle.get())}")

    def _pump(self):
        try:
            while True:
                kind, action, result, error = self.events.get_nowait()
                if kind == "reply":
                    self._log(f"← {result}")
                elif kind == "disconnected":
                    self.connected = False
                    self.centered = False
                    self.status.set("BLE disconnected; reconnect to continue")
                    self._update_buttons()
                elif kind == "done":
                    self.busy = False
                    if error:
                        self._log(f"{action}: {error}")
                        self.status.set(error)
                        if action == "connect":
                            self.connected = False
                            self.centered = False
                    elif action == "scan":
                        self.devices = result
                        self.device_list.delete(0, "end")
                        for name, address, rssi in result:
                            self.device_list.insert("end", f"{name}  ·  {address}  ·  RSSI {rssi}")
                        if result:
                            self.device_list.selection_set(0)
                            if len(result) == 1:
                                self.status.set("Hoops BLE module found; connecting…")
                                self.root.after(100, self.connect)
                            else:
                                self.status.set(f"Found {len(result)} BLE modules; choose one and press Connect")
                        else:
                            self.status.set("Hoops BLE module not found; check its LED and press Scan")
                        self._log(self.status.get())
                    elif action == "connect":
                        self.connected = True
                        self.centered = result.startswith("Target A")
                        self.status.set("Connected · choose C to center" if not self.centered else "Connected · ready")
                        self._log(self.status.get())
                    elif action == "disconnect":
                        self.connected = False
                        self.centered = False
                        self.status.set("Disconnected")
                    elif action.startswith("command:"):
                        if result.startswith("Ready: send C or A90"):
                            self.centered = False
                        elif result.startswith("OK: target A") or result.startswith("Target A"):
                            self.centered = True
                        self.status.set(result)
                    self._update_buttons()
        except queue.Empty:
            pass
        self.root.after(100, self._pump)

    def close(self):
        try:
            future = asyncio.run_coroutine_threadsafe(self.link.disconnect(), self.link.loop)
            future.result(timeout=3)
        except Exception:
            pass
        self.link.loop.call_soon_threadsafe(self.link.loop.stop)
        self.root.destroy()

    def run(self):
        try:
            self.root.mainloop()
        except KeyboardInterrupt:
            self.close()


if __name__ == "__main__":
    ControlWindow().run()

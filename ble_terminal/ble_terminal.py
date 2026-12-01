#!/usr/bin/env python3
"""Interaktives BLE-UART-Terminal fuer das Hoops-Projekt (macOS)."""

import argparse
import asyncio
import re

from bleak import BleakClient, BleakScanner


def short_uuid(uuid: str) -> str:
    uuid = uuid.lower()
    if uuid.startswith("0000") and uuid.endswith("-0000-1000-8000-00805f9b34fb"):
        return uuid[4:8]
    return uuid


def select_characteristic(characteristics, property_name: str, prompt: str):
    candidates = [c for c in characteristics if property_name in c.properties]
    preferred = [c for c in candidates if short_uuid(c.uuid) == "ffe1"]
    if len(preferred) == 1:
        return preferred[0]
    if len(candidates) == 1:
        return candidates[0]
    if not candidates:
        return None
    print(prompt)
    for index, char in enumerate(candidates, 1):
        print(f"  {index}: {char.uuid} ({', '.join(char.properties)})")
    while True:
        try:
            choice = int(input("Nummer: "))
            return candidates[choice - 1]
        except (ValueError, IndexError):
            print("Bitte eine gueltige Nummer eingeben.")


async def scan(timeout: float = 10.0):
    print(f"Suche {timeout:g} Sekunden nach BLE-Geraeten ...")
    found = await BleakScanner.discover(timeout=timeout, return_adv=True)
    devices = []
    for device, advertisement in found.values():
        name = advertisement.local_name or device.name or "(ohne Namen)"
        services = ", ".join(short_uuid(u) for u in advertisement.service_uuids)
        devices.append((name, device, services, advertisement.rssi))
    devices.sort(key=lambda item: item[3], reverse=True)
    likely = [
        item for item in devices
        if "ffe0" in item[2].lower()
        or any(word in item[0].lower() for word in ("hm", "bt", "ble", "cc2541"))
    ]
    if likely:
        devices = likely
    for index, (name, device, services, rssi) in enumerate(devices, 1):
        print(f"{index:2}: {name:22} RSSI {rssi:4}  {device.address}  {services}")
    return devices


async def terminal(device, inspect_only: bool, probe_only: bool):
    print(f"Verbinde mit {device.name or device.address} ...")
    loop = asyncio.get_running_loop()
    closing = False

    def on_disconnect(_client):
        if not closing:
            loop.call_soon_threadsafe(
                print, "\nBLE-Verbindung getrennt. Naechste Eingabe startet die Neuverbindung."
            )

    async with BleakClient(
        device, timeout=20.0, disconnected_callback=on_disconnect
    ) as client:
        characteristics = [
            char for service in client.services for char in service.characteristics
        ]
        if inspect_only:
            print("BLE-Charakteristiken:")
            for char in characteristics:
                print(f"  {char.uuid}: {', '.join(char.properties)}")
            closing = True
            return

        writable = [
            char for char in characteristics
            if "write" in char.properties or "write-without-response" in char.properties
        ]
        notify = select_characteristic(characteristics, "notify", "Empfangskanal waehlen:")
        if notify is None:
            notify = select_characteristic(characteristics, "indicate", "Empfangskanal waehlen:")
        write = select_characteristic(writable, "write", "Sendekanal waehlen:")
        if write is None:
            write = select_characteristic(
                writable, "write-without-response", "Sendekanal waehlen:"
            )
        if write is None:
            raise RuntimeError("Keine beschreibbare BLE-Charakteristik gefunden.")
        print(f"UART-Kanal: {short_uuid(write.uuid)}")

        got_reply = asyncio.Event()
        pending = bytearray()
        flush_handle = None

        def print_pending(partial: bool = False):
            nonlocal flush_handle
            if pending:
                message = bytes(pending).strip(b"\r\n\x00").decode(
                    "utf-8", errors="replace"
                )
                pending.clear()
                if message:
                    suffix = " [unvollstaendig]" if partial else ""
                    print(f"\nArduino: {message}{suffix}")
                    got_reply.set()
            flush_handle = None

        if notify is not None:
            def show_message(_char, data: bytearray):
                nonlocal flush_handle
                clean = bytes(data).replace(b"\x00", b"")
                if not clean:
                    return
                if flush_handle is not None:
                    flush_handle.cancel()
                    flush_handle = None
                pending.extend(clean)
                while b"\n" in pending:
                    split = pending.index(10)
                    line = bytes(pending[:split])
                    del pending[: split + 1]
                    if line.strip(b"\r\x00"):
                        message = line.rstrip(b"\r").decode("utf-8", errors="replace")
                        print(f"\nArduino: {message}")
                        got_reply.set()
                if pending:
                    flush_handle = asyncio.get_running_loop().call_later(
                        0.5, print_pending, True
                    )

            await client.start_notify(notify, show_message)
        else:
            print("Kein Benachrichtigungskanal: Senden funktioniert ggf. ohne Antwortanzeige.")

        if probe_only:
            await client.write_gatt_char(
                write, b"?\n", response="write" in write.properties
            )
            try:
                await asyncio.wait_for(got_reply.wait(), timeout=4.0)
                print("BLE-UART-Test erfolgreich.")
            except asyncio.TimeoutError:
                print("Keine Arduino-Antwort: UART-Verkabelung und 9600 Baud pruefen.")
            closing = True
            return

        print("Verbunden. Winkelsketch: zuerst C, dann A-E; s=Halt, ?=Status, q=Ende.")
        while True:
            try:
                command = (await asyncio.to_thread(input, "BLE> ")).strip()
            except (EOFError, KeyboardInterrupt):
                break
            if command.lower() == "q":
                break
            if not client.is_connected:
                raise ConnectionError(
                    f"Befehl {command or '(leer)'} nicht gesendet; Verbindung getrennt"
                )
            if command not in {"r", "R", "s", "S", "?", "a", "A", "b", "B", "c", "C", "d", "D", "e", "E"} and not re.fullmatch(
                r"[Aa]\d{1,3}", command
            ):
                print("A-E, A<Gradzahl>, s, ?, q (oder r fuer alten Sweep) eingeben.")
                continue
            try:
                await client.write_gatt_char(
                    write,
                    (command + "\n").encode("ascii"),
                    response="write" in write.properties,
                )
            except Exception as exc:
                raise ConnectionError(
                    f"Befehl {command} eventuell nicht gesendet: {exc}"
                ) from exc
        if notify is not None and client.is_connected:
            await client.stop_notify(notify)
        closing = True


async def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--scan", action="store_true", help="Nur BLE-Geraete anzeigen")
    parser.add_argument("--address", help="macOS-BLE-UUID aus dem Scan direkt waehlen")
    parser.add_argument("--inspect", action="store_true", help="Kanäle lesen, keine Befehle senden")
    parser.add_argument("--probe", action="store_true", help="Nur ? senden und Arduino-Antwort pruefen")
    args = parser.parse_args()

    devices = await scan()
    if args.scan:
        return

    if args.address:
        selected_address = args.address
    else:
        if not devices:
            raise RuntimeError("Kein passendes BLE-Geraet gefunden.")
        while True:
            try:
                number = int(input("Nummer des Hoops-Moduls: "))
                selected_address = devices[number - 1][1].address
                break
            except (ValueError, IndexError):
                print("Bitte eine Nummer aus der Liste eingeben.")

    while True:
        matches = [item[1] for item in devices if item[1].address == selected_address]
        if matches:
            try:
                await terminal(matches[0], args.inspect, args.probe)
                return
            except Exception as exc:
                if args.inspect or args.probe:
                    raise
                print(f"Verbindung unterbrochen: {exc}")
                print("Suche das Modul erneut. Danach ? fuer Status senden.")
        elif args.inspect or args.probe:
            raise RuntimeError("BLE-Adresse nicht im aktuellen Scan gefunden.")
        await asyncio.sleep(2)
        devices = await scan(timeout=5.0)


if __name__ == "__main__":
    try:
        asyncio.run(main())
    except Exception as exc:
        print(f"BLE-Fehler: {exc}")
        raise SystemExit(1) from exc

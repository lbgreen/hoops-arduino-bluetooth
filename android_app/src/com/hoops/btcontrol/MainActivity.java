package com.hoops.btcontrol;

import android.Manifest;
import android.app.Activity;
import android.app.AlertDialog;
import android.bluetooth.BluetoothAdapter;
import android.bluetooth.BluetoothDevice;
import android.bluetooth.BluetoothManager;
import android.bluetooth.BluetoothSocket;
import android.content.Context;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.graphics.Color;
import android.graphics.Typeface;
import android.graphics.drawable.GradientDrawable;
import android.os.Build;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.provider.Settings;
import android.view.Gravity;
import android.view.View;
import android.view.WindowManager;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.SeekBar;
import android.widget.TextView;
import android.widget.Toast;

import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.lang.reflect.Method;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.List;
import java.util.Set;
import java.util.UUID;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

/**
 * HC-05 / HC-06 (Bluetooth Classic SPP) controller for hoops_bluetooth_angle.ino.
 * HC-05 / HC-06(일반 블루투스 SPP)로 hoops_bluetooth_angle.ino 스케치를 조종합니다.
 *
 * Commands match the sketch: C (90 center, first), A..E presets, A<deg> 45..135, S stop, ? status.
 */
public class MainActivity extends Activity {

    private static final UUID SPP_UUID = UUID.fromString("00001101-0000-1000-8000-00805F9B34FB");
    private static final int MIN_ANGLE = 45;
    private static final int MAX_ANGLE = 135;
    private static final int CENTER_ANGLE = 90;
    private static final String[] PRESET_KEYS = {"A", "B", "C", "D", "E"};
    private static final int[] PRESET_ANGLES = {45, 67, 90, 112, 135};
    private static final int REQ_CONNECT = 1;
    private static final int MAX_LOG_LINES = 60;

    private final Handler ui = new Handler(Looper.getMainLooper());
    private final ExecutorService io = Executors.newSingleThreadExecutor();

    private BluetoothAdapter adapter;
    private volatile BluetoothSocket socket;
    private volatile OutputStream out;
    private Thread readerThread;
    private boolean centered = false;
    private int targetAngle = CENTER_ANGLE;

    private TextView statusView;
    private TextView angleView;
    private TextView logView;
    private ScrollView logScroll;
    private SeekBar slider;
    private Button connectButton;
    private final List<View> controlViews = new ArrayList<>();
    private final List<String> logLines = new ArrayList<>();
    private final StringBuilder rxBuffer = new StringBuilder();

    // ---------------------------------------------------------------- UI

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        setTitle("Hoops 기울기 조종");

        BluetoothManager manager = (BluetoothManager) getSystemService(Context.BLUETOOTH_SERVICE);
        adapter = manager != null ? manager.getAdapter() : null;

        ScrollView root = new ScrollView(this);
        LinearLayout col = new LinearLayout(this);
        col.setOrientation(LinearLayout.VERTICAL);
        int pad = dp(16);
        col.setPadding(pad, pad, pad, pad);
        root.addView(col);

        statusView = text("연결 안 됨", 16, true);
        statusView.setTextColor(Color.parseColor("#C92A2A"));
        col.addView(statusView);

        LinearLayout connRow = row();
        connectButton = button("기기 선택 / 연결", "#1971C2", v -> onConnectPressed());
        connRow.addView(connectButton, weight());
        connRow.addView(button("블루투스 설정", "#495057", v ->
                startActivity(new Intent(Settings.ACTION_BLUETOOTH_SETTINGS))), weight());
        col.addView(connRow);

        col.addView(spacer(12));
        TextView hint = text("처음엔 반드시 가운데(C)부터 누르세요.", 14, false);
        col.addView(hint);

        Button center = button("C  가운데 (90°)", "#2F9E44", v -> sendAngleCommand("C", CENTER_ANGLE));
        center.setTextSize(20);
        center.setMinHeight(dp(64));
        col.addView(center, fullWidth());
        controlViews.add(center);

        LinearLayout presets = row();
        for (int i = 0; i < PRESET_KEYS.length; i++) {
            final String key = PRESET_KEYS[i];
            final int angle = PRESET_ANGLES[i];
            if (key.equals("C")) continue;
            Button b = button(key + "\n" + angle + "°", "#5F3DC4", v -> sendAngleCommand(key, angle));
            presets.addView(b, weight());
            controlViews.add(b);
        }
        col.addView(presets);

        col.addView(spacer(12));
        angleView = text("목표 각도: " + CENTER_ANGLE + "°", 22, true);
        angleView.setGravity(Gravity.CENTER);
        col.addView(angleView, fullWidth());

        slider = new SeekBar(this);
        slider.setMax(MAX_ANGLE - MIN_ANGLE);
        slider.setProgress(CENTER_ANGLE - MIN_ANGLE);
        slider.setPadding(dp(16), dp(16), dp(16), dp(16));
        slider.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            @Override
            public void onProgressChanged(SeekBar s, int progress, boolean fromUser) {
                if (fromUser) angleView.setText("목표 각도: " + (MIN_ANGLE + progress) + "° (손 떼면 전송)");
            }

            @Override
            public void onStartTrackingTouch(SeekBar s) {
            }

            @Override
            public void onStopTrackingTouch(SeekBar s) {
                int angle = MIN_ANGLE + s.getProgress();
                sendAngleCommand("A" + angle, angle);
            }
        });
        col.addView(slider, fullWidth());
        controlViews.add(slider);

        LinearLayout stepRow = row();
        int[] steps = {-5, -1, 1, 5};
        for (final int step : steps) {
            Button b = button((step > 0 ? "+" : "") + step + "°", "#1864AB", v -> {
                int angle = clamp(targetAngle + step);
                sendAngleCommand("A" + angle, angle);
            });
            stepRow.addView(b, weight());
            controlViews.add(b);
        }
        col.addView(stepRow);

        col.addView(spacer(12));
        LinearLayout stopRow = row();
        Button stop = button("S  정지 (위치 유지)", "#E03131", v -> send("S"));
        stop.setTextSize(18);
        stop.setMinHeight(dp(60));
        stopRow.addView(stop, weight(2));
        Button status = button("?  상태", "#495057", v -> send("?"));
        stopRow.addView(status, weight(1));
        col.addView(stopRow);
        controlViews.add(stop);
        controlViews.add(status);

        col.addView(spacer(12));
        col.addView(text("아두이노 응답", 14, true));
        logView = new TextView(this);
        logView.setTypeface(Typeface.MONOSPACE);
        logView.setTextSize(13);
        logView.setTextColor(Color.parseColor("#212529"));
        logView.setPadding(dp(8), dp(8), dp(8), dp(8));
        GradientDrawable bg = new GradientDrawable();
        bg.setColor(Color.parseColor("#F1F3F5"));
        bg.setCornerRadius(dp(6));
        logView.setBackground(bg);
        logScroll = new ScrollView(this);
        logScroll.addView(logView);
        col.addView(logScroll, new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, dp(220)));

        setContentView(root);
        setControlsEnabled(false);

        if (adapter == null) {
            setStatus("이 폰은 블루투스를 지원하지 않습니다", false);
            connectButton.setEnabled(false);
        } else {
            log("HC-05/HC-06을 폰 블루투스 설정에서 먼저 페어링하세요 (PIN 1234 또는 0000).");
        }
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        closeSocket();
        io.shutdownNow();
    }

    // ---------------------------------------------------------- connect

    private void onConnectPressed() {
        if (socket != null) {
            closeSocket();
            setStatus("연결 끊음", false);
            return;
        }
        if (!hasConnectPermission()) {
            requestPermissions(new String[]{Manifest.permission.BLUETOOTH_CONNECT}, REQ_CONNECT);
            return;
        }
        if (!adapter.isEnabled()) {
            Toast.makeText(this, "블루투스를 먼저 켜 주세요", Toast.LENGTH_LONG).show();
            startActivity(new Intent(Settings.ACTION_BLUETOOTH_SETTINGS));
            return;
        }
        showDevicePicker();
    }

    private boolean hasConnectPermission() {
        return Build.VERSION.SDK_INT < 31
                || checkSelfPermission(Manifest.permission.BLUETOOTH_CONNECT) == PackageManager.PERMISSION_GRANTED;
    }

    @Override
    public void onRequestPermissionsResult(int requestCode, String[] permissions, int[] results) {
        if (requestCode == REQ_CONNECT) {
            if (results.length > 0 && results[0] == PackageManager.PERMISSION_GRANTED) {
                onConnectPressed();
            } else {
                Toast.makeText(this, "근처 기기 권한이 있어야 연결할 수 있습니다", Toast.LENGTH_LONG).show();
            }
        }
    }

    @SuppressWarnings("MissingPermission")
    private void showDevicePicker() {
        Set<BluetoothDevice> bonded;
        try {
            bonded = adapter.getBondedDevices();
        } catch (SecurityException e) {
            log("권한 오류: " + e.getMessage());
            return;
        }
        final List<BluetoothDevice> devices = new ArrayList<>();
        List<String> labels = new ArrayList<>();
        // HC-05/HC-06 first, then the rest.
        for (int pass = 0; pass < 2; pass++) {
            for (BluetoothDevice d : bonded) {
                String name = d.getName() == null ? "(이름 없음)" : d.getName();
                boolean hc = name.toUpperCase().contains("HC-0") || name.toUpperCase().contains("HC0");
                if ((pass == 0) == hc) {
                    devices.add(d);
                    labels.add(name + "\n" + d.getAddress());
                }
            }
        }
        if (devices.isEmpty()) {
            new AlertDialog.Builder(this)
                    .setTitle("페어링된 기기가 없습니다")
                    .setMessage("폰 블루투스 설정에서 HC-05 또는 HC-06을 먼저 페어링하세요.\nPIN은 보통 1234 (HC-05는 0000일 수도 있음).")
                    .setPositiveButton("블루투스 설정 열기", (d, w) ->
                            startActivity(new Intent(Settings.ACTION_BLUETOOTH_SETTINGS)))
                    .setNegativeButton("닫기", null)
                    .show();
            return;
        }
        new AlertDialog.Builder(this)
                .setTitle("연결할 모듈 선택")
                .setItems(labels.toArray(new String[0]), (d, which) -> connect(devices.get(which)))
                .setNegativeButton("취소", null)
                .show();
    }

    @SuppressWarnings("MissingPermission")
    private void connect(final BluetoothDevice device) {
        final String name = device.getName() == null ? device.getAddress() : device.getName();
        setStatus(name + " 연결 중...", false);
        connectButton.setEnabled(false);
        io.execute(() -> {
            BluetoothSocket s = null;
            try {
                s = device.createRfcommSocketToServiceRecord(SPP_UUID);
                s.connect();
            } catch (Exception first) {
                closeQuietly(s);
                s = null;
                try {
                    // Some HC modules only answer on RFCOMM channel 1.
                    // 일부 HC 모듈은 RFCOMM 채널 1로만 연결됩니다.
                    Method m = device.getClass().getMethod("createRfcommSocket", int.class);
                    s = (BluetoothSocket) m.invoke(device, 1);
                    s.connect();
                } catch (Exception second) {
                    closeQuietly(s);
                    final String msg = first.getMessage();
                    ui.post(() -> {
                        connectButton.setEnabled(true);
                        setStatus("연결 실패", false);
                        log("연결 실패: " + msg + "\n→ 모듈 전원, 페어링, 다른 기기 연결 여부를 확인하세요.");
                    });
                    return;
                }
            }
            try {
                out = s.getOutputStream();
                socket = s;
                startReader(s.getInputStream());
            } catch (IOException e) {
                closeQuietly(s);
                ui.post(() -> {
                    connectButton.setEnabled(true);
                    setStatus("연결 실패", false);
                });
                return;
            }
            ui.post(() -> {
                connectButton.setEnabled(true);
                connectButton.setText("연결 끊기");
                setStatus(name + " 연결됨", true);
                setControlsEnabled(true);
                log("연결됨. 상태 확인(?)을 보냅니다. 모터는 움직이지 않습니다.");
            });
            // Ask status without moving anything; the reply tells whether C was already sent.
            // 모터를 움직이지 않고 상태만 묻습니다. 응답으로 C를 이미 보냈는지 알 수 있습니다.
            writeLine("?");
        });
    }

    private void startReader(final InputStream in) {
        readerThread = new Thread(() -> {
            byte[] buf = new byte[256];
            try {
                while (true) {
                    int n = in.read(buf);
                    if (n < 0) break;
                    final String chunk = new String(buf, 0, n, StandardCharsets.US_ASCII);
                    ui.post(() -> onReceived(chunk));
                }
            } catch (IOException ignored) {
                // Socket closed.
            }
            ui.post(this::onDisconnected);
        }, "bt-reader");
        readerThread.start();
    }

    private void onReceived(String chunk) {
        rxBuffer.append(chunk);
        int nl;
        while ((nl = indexOfNewline(rxBuffer)) >= 0) {
            String line = rxBuffer.substring(0, nl).trim();
            rxBuffer.delete(0, nl + 1);
            if (line.isEmpty()) continue;
            log("← " + line);
            if (line.startsWith("Ready")) {
                centered = false;
            } else if (line.startsWith("Target A") || line.startsWith("OK: target A")) {
                centered = true;
                int a = parseAngle(line);
                if (a > 0) showTarget(a);
            } else if (line.startsWith("ERR: center")) {
                centered = false;
                Toast.makeText(this, "먼저 C(가운데)를 누르세요", Toast.LENGTH_SHORT).show();
            }
        }
    }

    private void onDisconnected() {
        if (socket == null) return;
        closeSocket();
        setStatus("연결 끊김", false);
        log("연결이 끊겼습니다. 아두이노는 마지막 목표 위치를 유지합니다.");
    }

    private void closeSocket() {
        BluetoothSocket s = socket;
        socket = null;
        out = null;
        closeQuietly(s);
        if (connectButton != null) {
            connectButton.setText("기기 선택 / 연결");
            connectButton.setEnabled(adapter != null);
        }
        setControlsEnabled(false);
    }

    private static void closeQuietly(BluetoothSocket s) {
        if (s == null) return;
        try {
            s.close();
        } catch (IOException ignored) {
        }
    }

    // ---------------------------------------------------------- commands

    private void sendAngleCommand(String command, int angle) {
        if (!centered && angle != CENTER_ANGLE) {
            Toast.makeText(this, "먼저 C(가운데)를 누르세요", Toast.LENGTH_SHORT).show();
            slider.setProgress(targetAngle - MIN_ANGLE);
            return;
        }
        showTarget(angle);
        send(command);
    }

    private void send(String command) {
        if (out == null) {
            Toast.makeText(this, "먼저 연결하세요", Toast.LENGTH_SHORT).show();
            return;
        }
        log("→ " + command);
        io.execute(() -> writeLine(command));
    }

    private void writeLine(String command) {
        OutputStream o = out;
        if (o == null) return;
        try {
            o.write((command + "\n").getBytes(StandardCharsets.US_ASCII));
            o.flush();
        } catch (IOException e) {
            ui.post(this::onDisconnected);
        }
    }

    private void showTarget(int angle) {
        targetAngle = angle;
        angleView.setText("목표 각도: " + angle + "°");
        slider.setProgress(angle - MIN_ANGLE);
    }

    // ------------------------------------------------------------ helpers

    private static int clamp(int angle) {
        return Math.max(MIN_ANGLE, Math.min(MAX_ANGLE, angle));
    }

    private static int indexOfNewline(StringBuilder sb) {
        for (int i = 0; i < sb.length(); i++) {
            char c = sb.charAt(i);
            if (c == '\n' || c == '\r') return i;
        }
        return -1;
    }

    private static int parseAngle(String line) {
        int i = line.indexOf('A', line.indexOf("arget") + 1);
        if (i < 0) return -1;
        int v = 0;
        boolean any = false;
        for (int j = i + 1; j < line.length() && Character.isDigit(line.charAt(j)); j++) {
            v = v * 10 + (line.charAt(j) - '0');
            any = true;
        }
        return any ? v : -1;
    }

    private void setStatus(String s, boolean ok) {
        statusView.setText(s);
        statusView.setTextColor(Color.parseColor(ok ? "#2F9E44" : "#C92A2A"));
    }

    private void setControlsEnabled(boolean enabled) {
        for (View v : controlViews) {
            v.setEnabled(enabled);
            v.setAlpha(enabled ? 1f : 0.4f);
        }
    }

    private void log(String line) {
        for (String l : line.split("\n")) logLines.add(l);
        while (logLines.size() > MAX_LOG_LINES) logLines.remove(0);
        StringBuilder sb = new StringBuilder();
        for (String l : logLines) sb.append(l).append('\n');
        logView.setText(sb);
        logScroll.post(() -> logScroll.fullScroll(View.FOCUS_DOWN));
    }

    private int dp(int v) {
        return Math.round(v * getResources().getDisplayMetrics().density);
    }

    private TextView text(String s, int sp, boolean bold) {
        TextView t = new TextView(this);
        t.setText(s);
        t.setTextSize(sp);
        t.setTextColor(Color.parseColor("#212529"));
        if (bold) t.setTypeface(Typeface.DEFAULT_BOLD);
        t.setPadding(0, dp(4), 0, dp(4));
        return t;
    }

    private Button button(String label, String color, View.OnClickListener onClick) {
        Button b = new Button(this);
        b.setText(label);
        b.setAllCaps(false);
        b.setTextColor(Color.WHITE);
        b.setTextSize(16);
        GradientDrawable bg = new GradientDrawable();
        bg.setColor(Color.parseColor(color));
        bg.setCornerRadius(dp(8));
        b.setBackground(bg);
        b.setMinHeight(dp(52));
        b.setOnClickListener(onClick);
        return b;
    }

    private LinearLayout row() {
        LinearLayout r = new LinearLayout(this);
        r.setOrientation(LinearLayout.HORIZONTAL);
        return r;
    }

    private LinearLayout.LayoutParams weight() {
        return weight(1);
    }

    private LinearLayout.LayoutParams weight(float w) {
        LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(0, LinearLayout.LayoutParams.WRAP_CONTENT, w);
        lp.setMargins(dp(4), dp(4), dp(4), dp(4));
        return lp;
    }

    private LinearLayout.LayoutParams fullWidth() {
        LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, LinearLayout.LayoutParams.WRAP_CONTENT);
        lp.setMargins(dp(4), dp(4), dp(4), dp(4));
        return lp;
    }

    private View spacer(int h) {
        View v = new View(this);
        v.setLayoutParams(new LinearLayout.LayoutParams(1, dp(h)));
        return v;
    }
}

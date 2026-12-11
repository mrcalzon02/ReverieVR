package io.github.mrcalzon02.reverievr;

/** Transport-independent Wii Remote input reports; no pairing or pose inference. */
final class WiiRemoteReport {
    static final int BUTTON_MASK = 0x1f9f;
    final int buttons, ax, ay, az;
    final int[] irX, irY;

    private WiiRemoteReport(int buttons, int ax, int ay, int az, int[] x, int[] y) {
        this.buttons = buttons; this.ax = ax; this.ay = ay; this.az = az;
        irX = x; irY = y;
    }

    /** Accept exact normalized HID reports, optionally prefixed by Bluetooth 0xa1. */
    static WiiRemoteReport decode(byte[] report) {
        if (report == null || report.length == 0) return null;
        int p = u(report[0]) == 0xa1 ? 1 : 0;
        if (p == report.length) return null;
        int mode = u(report[p]);
        int size = mode == 0x30 ? 3 : mode == 0x31 ? 6 : mode == 0x33 ? 18 : 0;
        if (size == 0 || report.length - p != size) return null;
        int b0 = u(report[p+1]), b1 = u(report[p+2]);
        int buttons = ((b0 << 8) | b1) & BUTTON_MASK;
        int ax = -1, ay = -1, az = -1;
        if (mode != 0x30) {
            ax = (u(report[p+3]) << 2) | ((b0 >> 5) & 3);
            ay = (u(report[p+4]) << 2) | ((b1 >> 4) & 2);
            az = (u(report[p+5]) << 2) | ((b1 >> 5) & 2);
        }
        int[] x = new int[4], y = new int[4];
        java.util.Arrays.fill(x, -1); java.util.Arrays.fill(y, -1);
        if (mode == 0x33) {
            for (int i = 0; i < 4; i++) {
                int k = p + 6 + i*3, hi = u(report[k+2]);
                int px = u(report[k]) | ((hi & 0x30) << 4);
                int py = u(report[k+1]) | ((hi & 0xc0) << 2);
                if (py < 768) { x[i] = px; y[i] = py; }
            }
        }
        return new WiiRemoteReport(buttons, ax, ay, az, x, y);
    }

    /** Only an unambiguous two-blob observation is usable for initial calibration. */
    double[] twoBlobCenter() {
        int count = 0, x = 0, y = 0, first = -1, second = -1;
        for (int i = 0; i < 4; i++) if (irX[i] >= 0 && irY[i] >= 0) {
            if (count == 0) first = i; else if (count == 1) second = i;
            count++; x += irX[i]; y += irY[i];
        }
        if (count != 2 || (irX[first] == irX[second] && irY[first] == irY[second])) return null;
        return new double[]{x / 2.0 / 1023.0, y / 2.0 / 767.0};
    }

    private static int u(byte b) { return b & 255; }
}

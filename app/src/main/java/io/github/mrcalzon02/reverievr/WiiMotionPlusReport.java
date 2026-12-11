package io.github.mrcalzon02.reverievr;

/** Six-byte, already-decoded MotionPlus extension payload, not a transport. */
final class WiiMotionPlusReport {
    final int yaw, roll, pitch;
    final boolean yawSlow, rollSlow, pitchSlow, extensionConnected;
    private WiiMotionPlusReport(byte[] b) {
        yaw = value(b[0], b[3]); roll = value(b[1], b[4]); pitch = value(b[2], b[5]);
        yawSlow = (b[3] & 2) != 0; pitchSlow = (b[3] & 1) != 0;
        rollSlow = (b[4] & 2) != 0; extensionConnected = (b[4] & 1) != 0;
    }
    static WiiMotionPlusReport decode(byte[] b) {
        if (b == null || b.length != 6 || (b[5] & 3) != 2) return null;
        return new WiiMotionPlusReport(b);
    }
    private static int value(byte lo, byte hi) { return (lo & 255) | ((hi & 252) << 6); }
    boolean allSlow() { return yawSlow && rollSlow && pitchSlow; }

    /** Explicit per-axis calibration; do not assume identical device scale. */
    static final class Axis {
        final double slowZero, fastZero, slowCountsPerDegree, fastCountsPerDegree;
        Axis(double sz, double fz, double ss, double fs) {
            if (!Double.isFinite(sz) || !Double.isFinite(fz) || sz < 0 || sz > 16383
                || fz < 0 || fz > 16383 || !Double.isFinite(ss) || !Double.isFinite(fs)
                || ss <= 0 || fs <= 0) throw new IllegalArgumentException("gyro calibration");
            slowZero=sz; fastZero=fz; slowCountsPerDegree=ss; fastCountsPerDegree=fs;
        }
        double rate(int raw, boolean slow) {
            return (raw - (slow ? slowZero : fastZero)) / (slow ? slowCountsPerDegree : fastCountsPerDegree);
        }
    }
    /** Returns sensor-axis rates, not a world-space aim or camera orientation. */
    double[] rates(Axis y, Axis r, Axis p) {
        return new double[]{y.rate(yaw,yawSlow), r.rate(roll,rollSlow), p.rate(pitch,pitchSlow)};
    }

    /** Explicit stationary calibration window; rejects motion, gaps and duplicate time. */
    static final class BiasWindow {
        private int count;
        private long first, last;
        private final long[] sum = new long[3];
        private final int[] low = new int[3], high = new int[3];
        void reset() { count=0; first=last=0; java.util.Arrays.fill(sum,0); }
        boolean add(WiiMotionPlusReport r, long nanos) {
            if (r == null || !r.allSlow() || nanos < 0) { reset(); return false; }
            if (count > 0 && (nanos <= last || nanos-last > 100_000_000L)) { reset(); return false; }
            int[] v={r.yaw,r.roll,r.pitch};
            for (int i=0;i<3;i++) {
                if (Math.abs(v[i]-8192)>512 || (count>0 && Math.max(high[i],v[i])-Math.min(low[i],v[i])>32)) {
                    reset(); return false;
                }
            }
            if (count==0) first=nanos;
            for(int i=0;i<3;i++) { low[i]=count==0?v[i]:Math.min(low[i],v[i]); high[i]=count==0?v[i]:Math.max(high[i],v[i]); sum[i]+=v[i]; }
            last=nanos; count++;
            if (count>2000) { reset(); return false; }
            return true;
        }
        double[] result(long now) {
            if(count<40 || last-first<1_000_000_000L || now<last || now-last>100_000_000L) return null;
            return new double[]{(double)sum[0]/count,(double)sum[1]/count,(double)sum[2]/count};
        }
    }
}

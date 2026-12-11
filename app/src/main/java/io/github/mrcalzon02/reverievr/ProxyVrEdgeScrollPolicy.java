package io.github.mrcalzon02.reverievr;

/** Projection-only camera rate policy; does not read Android or headset state. */
final class ProxyVrEdgeScrollPolicy {
    static final double HARD_MAX_RATE = 90.0; // degrees per second, combined
    static final double HARD_MAX_PITCH = 89.0; // avoid the vertical singularity
    static final double MAX_FRAME_SECONDS = 0.05; // discard pause/resume backlog
    static final Settings DEFAULTS = new Settings(true, 15, 45, 30, 45, 85, false);

    static final class Settings {
        final boolean enabled, invertVertical;
        final double edgePercent, yawRate, pitchRate, combinedRate, pitchLimit;
        Settings(boolean enabled, double edgePercent, double yawRate, double pitchRate,
                 double combinedRate, double pitchLimit, boolean invertVertical) {
            this.enabled = enabled;
            this.edgePercent = bounded(edgePercent, 5, 30, 15);
            this.yawRate = bounded(yawRate, 0, HARD_MAX_RATE, 45);
            this.pitchRate = bounded(pitchRate, 0, HARD_MAX_RATE, 30);
            this.combinedRate = bounded(combinedRate, 0, HARD_MAX_RATE, 45);
            this.pitchLimit = bounded(pitchLimit, 0, HARD_MAX_PITCH, 85);
            this.invertVertical = invertVertical;
        }
    }

    static final class Motion {
        final double yawDegrees, pitchDegrees;
        Motion(double yawDegrees, double pitchDegrees) {
            this.yawDegrees = yawDegrees;
            this.pitchDegrees = pitchDegrees;
        }
    }

    /** x/y are calibrated screen coordinates [-1,1], positive right/up.
     *  Input must be independent of the accumulated camera orientation.
     *  eligible=false for stale input, pause, drag, disconnect or inactive mode.
     */
    static Motion advance(Settings s, double yaw, double pitch, double x, double y,
                          double seconds, boolean eligible) {
        yaw = wrap(finite(yaw) ? yaw : 0);
        pitch = bounded(pitch, -s.pitchLimit, s.pitchLimit, 0);
        if (!s.enabled || !eligible || !finite(x) || !finite(y)
            || !finite(seconds) || seconds <= 0) return new Motion(yaw, pitch);
        double yawVelocity = edge(x, s.edgePercent) * s.yawRate;
        double pitchVelocity = edge(y, s.edgePercent) * s.pitchRate
            * (s.invertVertical ? -1 : 1);
        double magnitude = Math.hypot(yawVelocity, pitchVelocity);
        if (magnitude > s.combinedRate) {
            double scale = s.combinedRate / magnitude;
            yawVelocity *= scale;
            pitchVelocity *= scale;
        }
        double dt = Math.min(seconds, MAX_FRAME_SECONDS);
        return new Motion(wrap(yaw + yawVelocity * dt),
            bounded(pitch + pitchVelocity * dt, -s.pitchLimit, s.pitchLimit, 0));
    }

    private static double edge(double coordinate, double percent) {
        double width = percent / 50.0;
        double strength = Math.max(0, Math.min(1, (Math.abs(coordinate) - (1 - width)) / width));
        return Math.copySign(strength * strength, coordinate);
    }
    private static double wrap(double angle) {
        double value = angle % 360;
        return value < 0 ? value + 360 : value;
    }
    private static boolean finite(double v) { return Double.isFinite(v); }
    private static double bounded(double value, double min, double max, double fallback) {
        return Math.max(min, Math.min(max, finite(value) ? value : fallback));
    }
    private ProxyVrEdgeScrollPolicy() { }
}

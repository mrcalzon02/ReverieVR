package io.github.mrcalzon02.reverievr;

/** GL-thread release-to-rearm gate for projection input. Times share nanoTime. */
final class ProxyVrControlGate {
    static final long MAX_AGE_NANOS = 150_000_000L;
    private boolean armed;
    private long blockedAfter = -1, lastSample = -1;

    void reset(long now) {
        armed = false;
        blockedAfter = Math.max(blockedAfter, Math.max(now, lastSample));
    }

    boolean update(long now, long received, boolean available, boolean released) {
        if (!available || now <= 0 || received <= 0 || received > now
                || now - received > MAX_AGE_NANOS || received < lastSample) {
            reset(now);
            return false;
        }
        lastSample = received;
        if (!armed && released && received > blockedAfter) armed = true;
        return armed;
    }
}

package io.github.mrcalzon02.reverievr;

/** Versioned, projector-only settings. Never modifies headset preferences. */
final class ProxyVrSettings {
    static final double DEFAULT_VERTICAL_FOV = 60;
    final ProxyVrEdgeScrollPolicy.Settings edge;
    final double verticalFov;
    final boolean ceiling;

    ProxyVrSettings(ProxyVrEdgeScrollPolicy.Settings edge, double verticalFov, boolean ceiling) {
        this.edge = java.util.Objects.requireNonNull(edge);
        this.verticalFov = Double.isFinite(verticalFov)
            ? Math.max(30, Math.min(100, verticalFov)) : DEFAULT_VERTICAL_FOV;
        this.ceiling = ceiling;
    }
    static ProxyVrSettings defaults() {
        return new ProxyVrSettings(ProxyVrEdgeScrollPolicy.DEFAULTS, DEFAULT_VERTICAL_FOV, false);
    }
    String encode() {
        return "1," + (edge.enabled ? "1" : "0") + "," + edge.edgePercent + ","
            + edge.yawRate + "," + edge.pitchRate + "," + edge.combinedRate + ","
            + edge.pitchLimit + "," + (edge.invertVertical ? "1" : "0") + ","
            + verticalFov + "," + (ceiling ? "1" : "0");
    }
    /** Invalid or unknown schemas use conservative defaults without rewriting storage. */
    static ProxyVrSettings decode(String encoded) {
        if (encoded == null || encoded.length() > 512) return defaults();
        String[] p = encoded.split(",", -1);
        if (p.length != 10 || !"1".equals(p[0])) return defaults();
        try {
            return new ProxyVrSettings(new ProxyVrEdgeScrollPolicy.Settings(
                flag(p[1]), number(p[2]), number(p[3]), number(p[4]),
                number(p[5]), number(p[6]), flag(p[7])), number(p[8]), flag(p[9]));
        } catch (IllegalArgumentException ex) { return defaults(); }
    }
    /** Both pointer and projection must consume the same aspect-derived FOV. */
    double horizontalFov(double aspect) {
        if (!Double.isFinite(aspect) || aspect <= 0) throw new IllegalArgumentException("aspect");
        double result = Math.toDegrees(2 * Math.atan(aspect * Math.tan(Math.toRadians(verticalFov / 2))));
        if (result < 10 || result > 160) throw new IllegalArgumentException("unsupported projection aspect");
        return result;
    }
    private static double number(String s) {
        double v = Double.parseDouble(s);
        if (!Double.isFinite(v)) throw new IllegalArgumentException("nonfinite setting");
        return v;
    }
    private static boolean flag(String s) {
        if ("1".equals(s)) return true;
        if ("0".equals(s)) return false;
        throw new IllegalArgumentException("boolean setting");
    }
}

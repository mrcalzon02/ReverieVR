package io.github.mrcalzon02.reverievr;

/** Standalone host regression; javac and java only. */
public final class ProxyVrEdgeScrollPolicyTest {
    private static int checks;
    private static void near(double actual, double expected) {
        checks++;
        if (Math.abs(actual - expected) > 1e-8 || !Double.isFinite(actual))
            throw new AssertionError(actual + " != " + expected);
    }
    public static void main(String[] args) {
        var s = ProxyVrEdgeScrollPolicy.DEFAULTS;
        var m = ProxyVrEdgeScrollPolicy.advance(s, 10, 5, 0.5, -0.5, .02, true);
        near(m.yawDegrees,10); near(m.pitchDegrees,5);
        m = ProxyVrEdgeScrollPolicy.advance(s, 0, 0, .85, 0, .02, true);
        near(m.yawDegrees, .225);
        m = ProxyVrEdgeScrollPolicy.advance(s, 0, 0, 1, 1, .02, true);
        near(Math.hypot(m.yawDegrees,m.pitchDegrees), .9);
        m = ProxyVrEdgeScrollPolicy.advance(s, 359, 84.9, 1, 1, .05, true);
        near(m.pitchDegrees,85);
        near(m.yawDegrees, (359 + 45*45/Math.hypot(45,30)*.05)%360);
        m = ProxyVrEdgeScrollPolicy.advance(s, 0, -85, 0, 1, .02, true);
        near(m.pitchDegrees,-84.4);
        m = ProxyVrEdgeScrollPolicy.advance(s, 10, 5, 1, 1, 10, false);
        near(m.yawDegrees,10); near(m.pitchDegrees,5);
        m = ProxyVrEdgeScrollPolicy.advance(s, 10, 5, 1, 0, 10, true);
        near(m.yawDegrees,12.25);
        m = ProxyVrEdgeScrollPolicy.advance(s, 10, 5, Double.NaN, 1, .02, true);
        near(m.yawDegrees,10); near(m.pitchDegrees,5);
        var extreme = new ProxyVrEdgeScrollPolicy.Settings(true,100,1000,1000,1000,180,true);
        near(extreme.edgePercent,30); near(extreme.pitchLimit,89);
        m = ProxyVrEdgeScrollPolicy.advance(extreme, 0, 0, 1, 1, .02, true);
        near(Math.hypot(m.yawDegrees,m.pitchDegrees),1.8);
        near(m.pitchDegrees,-1.8/Math.sqrt(2));
        var disabled = new ProxyVrEdgeScrollPolicy.Settings(false,15,45,30,45,85,false);
        m = ProxyVrEdgeScrollPolicy.advance(disabled, 10, 5, 1, 1, .02, true);
        near(m.yawDegrees,10); near(m.pitchDegrees,5);
        for(int fps : new int[]{30,60,90}) {
            double yaw=0,pitch=0;
            for(int i=0;i<fps;i++) {
                m=ProxyVrEdgeScrollPolicy.advance(s,yaw,pitch,1,0,1.0/fps,true);
                yaw=m.yawDegrees; pitch=m.pitchDegrees;
            }
            near(yaw,45); near(pitch,0);
        }
        System.out.println("PASS ProxyVR edge-scroll: " + checks + " assertions");
    }
}

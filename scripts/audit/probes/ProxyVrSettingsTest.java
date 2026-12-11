package io.github.mrcalzon02.reverievr;

public final class ProxyVrSettingsTest {
    private static int n;
    private static void check(boolean b) { if (!b) throw new AssertionError("check " + (n+1)); n++; }
    private static void near(double a,double b) { check(Double.isFinite(a) && Math.abs(a-b)<1e-8); }
    public static void main(String[] args) {
        ProxyVrSettings d = ProxyVrSettings.defaults();
        near(d.verticalFov,60); check(!d.ceiling); check(d.edge.enabled); near(d.edge.combinedRate,45);
        ProxyVrSettings s = new ProxyVrSettings(new ProxyVrEdgeScrollPolicy.Settings(false,20,75,25,35,70,true),72,true);
        ProxyVrSettings p = ProxyVrSettings.decode(s.encode());
        check(p.encode().equals(s.encode())); check(!p.edge.enabled); check(p.edge.invertVertical); check(p.ceiling);
        near(p.edge.edgePercent,20); near(p.edge.yawRate,75); near(p.edge.pitchRate,25); near(p.edge.combinedRate,35); near(p.edge.pitchLimit,70); near(p.verticalFov,72);
        for(String bad : new String[]{null,"","2,1,15,45,30,45,85,0,60,0","1,x,15,45,30,45,85,0,60,0","1,1,15,NaN,30,45,85,0,60,0","1,1,15,45,30,45,85,0,Infinity,0","1,1,15,45,30,45,85,0,60,0,extra","x".repeat(513)}) check(ProxyVrSettings.decode(bad).encode().equals(d.encode()));
        p=ProxyVrSettings.decode("1,1,999,999,-2,999,999,0,999,0");
        near(p.edge.edgePercent,30); near(p.edge.yawRate,90); near(p.edge.pitchRate,0); near(p.edge.combinedRate,90); near(p.edge.pitchLimit,89); near(p.verticalFov,100);
        near(d.horizontalFov(1),60); near(Math.tan(Math.toRadians(d.horizontalFov(16.0/9)/2))/Math.tan(Math.toRadians(d.verticalFov/2)),16.0/9);
        for(double bad : new double[]{0,-1,Double.NaN,Double.POSITIVE_INFINITY,10000}) {try {d.horizontalFov(bad);throw new AssertionError("accepted invalid aspect");}catch(IllegalArgumentException ex){n++;}}
        System.out.println("PASS ProxyVR settings checks="+n);
    }
}

package io.github.mrcalzon02.reverievr;

public final class ProxyVrControlGateTest {
    private static int checks;
    private static void check(boolean value) {
        if (!value) throw new AssertionError("check " + (checks + 1));
        checks++;
    }
    private static long ms(long n) { return n * 1_000_000L; }
    public static void main(String[] args) {
        ProxyVrControlGate g = new ProxyVrControlGate();
        check(!g.update(ms(100),ms(99),true,false));
        check(g.update(ms(101),ms(100),true,true));
        check(g.update(ms(102),ms(101),true,false));
        check(g.update(ms(251),ms(101),true,false));
        check(!g.update(ms(252),ms(101),true,false));
        check(!g.update(ms(253),ms(253),true,false));
        check(!g.update(ms(254),ms(252),true,true));
        check(g.update(ms(255),ms(255),true,true));
        check(g.update(ms(256),ms(256),true,false));
        check(!g.update(ms(257),ms(256),false,false));
        check(!g.update(ms(258),ms(257),true,true));
        check(!g.update(ms(259),ms(258),true,false));
        check(g.update(ms(260),ms(259),true,true));
        g.reset(ms(261));
        check(!g.update(ms(262),ms(260),true,true));
        check(!g.update(ms(263),ms(262),true,false));
        check(g.update(ms(264),ms(264),true,true));
        check(!g.update(ms(265),ms(266),true,true));
        check(!g.update(ms(266),0,true,true));
        check(g.update(ms(268),ms(267),true,true));
        check(g.update(ms(269),ms(267),true,false));
        check(!g.update(ms(270),ms(266),true,true));
        check(!g.update(ms(271),ms(270),true,true));
        check(g.update(ms(272),ms(272),true,true));
        System.out.println("PASS ProxyVR control gate: " + checks + " assertions");
    }
}

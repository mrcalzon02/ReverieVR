package io.github.mrcalzon02.reverievr;
final class WiiMotionPlusProbe {
    static int n;
    static void check(boolean b){if(!b)throw new AssertionError("check "+(n+1));n++;}
    static byte[] packet(int y,int r,int p,int flags,int rollFlags,int marker){return new byte[]{(byte)y,(byte)r,(byte)p,(byte)((y>>6&252)|flags),(byte)((r>>6&252)|rollFlags),(byte)((p>>6&252)|marker)};}
    static WiiMotionPlusReport sample(int y,int r,int p){return WiiMotionPlusReport.decode(packet(y,r,p,3,2,2));}
    public static void main(String[] args){
        WiiMotionPlusReport a=WiiMotionPlusReport.decode(packet(0x1234,0x2345,0x3456,2,1,2));
        check(a.yaw==0x1234);check(a.roll==0x2345);check(a.pitch==0x3456);check(a.yawSlow);check(!a.rollSlow);check(!a.pitchSlow);check(a.extensionConnected);
        check(WiiMotionPlusReport.decode(null)==null);check(WiiMotionPlusReport.decode(new byte[5])==null);check(WiiMotionPlusReport.decode(packet(1,2,3,3,2,0))==null);check(WiiMotionPlusReport.decode(packet(1,2,3,3,2,3))==null);
        a=sample(0,16383,8192);check(a.yaw==0&&a.roll==16383&&a.pitch==8192);check(a.allSlow());
        WiiMotionPlusReport.Axis c=new WiiMotionPlusReport.Axis(8000,8100,20,5);
        a=WiiMotionPlusReport.decode(packet(8040,8110,7980,3,0,2));double[] v=a.rates(c,c,c);check(v[0]==2);check(v[1]==2);check(v[2]==-1);
        try{new WiiMotionPlusReport.Axis(8000,8000,Double.NaN,5);throw new AssertionError();}catch(IllegalArgumentException expected){n++;}
        WiiMotionPlusReport.BiasWindow w=new WiiMotionPlusReport.BiasWindow();check(w.result(0)==null);
        for(int i=0;i<=50;i++)if(!w.add(sample(8180+i%2,8200,8190),i*20_000_000L))throw new AssertionError("stationary");
        v=w.result(1_000_000_000L);check(v!=null);check(Math.abs(v[0]-8180.5)<.02);check(v[1]==8200);check(v[2]==8190);check(w.result(1_200_000_000L)==null);
        check(!w.add(sample(8300,8200,8190),1_020_000_000L));check(w.result(1_020_000_000L)==null);check(w.add(sample(8192,8192,8192),2_000_000_000L));check(!w.add(sample(8192,8192,8192),2_000_000_000L));
        check(w.add(sample(8192,8192,8192),3_000_000_000L));check(!w.add(sample(8192,8192,8192),3_200_000_000L));check(!w.add(a,3_220_000_000L));check(!w.add(null,4_000_000_000L));
        System.out.println("PASS MotionPlus checks="+n+" (synthetic)");
    }
}

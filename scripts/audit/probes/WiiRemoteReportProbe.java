package io.github.mrcalzon02.reverievr;

final class WiiRemoteReportProbe {
    static int count;
    static void check(boolean ok) { if (!ok) throw new AssertionError("check " + (count+1)); count++; }
    static byte[] bytes(int... data) { byte[] b = new byte[data.length]; for (int i=0;i<data.length;i++) b[i]=(byte)data[i]; return b; }
    public static void main(String[] args) {
        WiiRemoteReport a = WiiRemoteReport.decode(bytes(0x30,0x01,0x08));
        check(a.buttons==0x0108); check(a.ax==-1); check(a.twoBlobCenter()==null);
        check(WiiRemoteReport.decode(bytes(0xa1,0x30,0x00,0x80)).buttons==0x80);
        a=WiiRemoteReport.decode(bytes(0x31,0x60,0x68,128,129,130));
        check(a.buttons==8); check(a.ax==515); check(a.ay==518); check(a.az==522);
        byte[] ir=bytes(0x33,0,0,128,128,128,0,0,0x51,0,0,0x92,255,255,255,255,255,255);
        a=WiiRemoteReport.decode(ir); check(a.irX[0]==256); check(a.irY[0]==256); check(a.irX[1]==256); check(a.irY[1]==512); check(a.irX[2]==-1);
        double[] c=a.twoBlobCenter(); check(Math.abs(c[0]-256.0/1023)<1e-10); check(Math.abs(c[1]-384.0/767)<1e-10);
        ir[12]=0;ir[13]=0;ir[14]=0;check(WiiRemoteReport.decode(ir).twoBlobCenter()==null);
        check(WiiRemoteReport.decode(null)==null);check(WiiRemoteReport.decode(bytes())==null);check(WiiRemoteReport.decode(bytes(0xa1))==null);
        check(WiiRemoteReport.decode(bytes(0x31,0,0))==null);check(WiiRemoteReport.decode(bytes(0x30,0,0,0))==null);check(WiiRemoteReport.decode(bytes(0x37,0,0))==null);
        System.out.println("PASS Wii Remote synthetic report checks="+count);
    }
}

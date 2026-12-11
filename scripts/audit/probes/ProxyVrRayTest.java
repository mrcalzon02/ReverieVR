package io.github.mrcalzon02.reverievr;
public final class ProxyVrRayTest {
    static int checks;
    static void check(boolean b){++checks;if(!b)throw new AssertionError("check "+checks);}
    static void near(double x,double y){check(Double.isFinite(x)&&Math.abs(x-y)<1e-6);}
    static float[] view(double yaw,double pitch,double x,double y,double z){
        double a=Math.toRadians(yaw),b=Math.toRadians(pitch),c=Math.cos(a),s=Math.sin(a),d=Math.cos(b),t=Math.sin(b);
        float[] m={(float)c,(float)(-s*t),(float)(-s*d),0,0,(float)d,(float)-t,0,(float)s,(float)(c*t),(float)(c*d),0,0,0,0,1};
        m[12]=(float)-(m[0]*x+m[4]*y+m[8]*z);m[13]=(float)-(m[1]*x+m[5]*y+m[9]*z);m[14]=(float)-(m[2]*x+m[6]*y+m[10]*z);return m;
    }
    public static void main(String[] args){
        float[] o=new float[3],d=new float[3];float[] m=view(0,0,3,2,-7);
        check(ProxyVrRay.write(m,0,0,90,60,o,d));near(o[0],3);near(o[1],2);near(o[2],-7);near(d[0],0);near(d[1],0);near(d[2],-1);
        check(ProxyVrRay.write(m,1,0,90,60,o,d));near(d[0],Math.sqrt(.5));near(d[2],-Math.sqrt(.5));
        check(ProxyVrRay.write(m,0,1,90,60,o,d));near(d[1],.5);near(d[2],-Math.sqrt(.75));
        m=view(90,30,4,2,-3);check(ProxyVrRay.write(m,0,0,90,60,o,d));near(o[0],4);near(o[1],2);near(o[2],-3);near(d[0],Math.sqrt(.75));near(d[1],.5);near(d[2],0);
        for(int yaw=0;yaw<360;yaw+=45)for(int pitch=-75;pitch<=75;pitch+=15){
            m=view(yaw,pitch,-2,1,5);check(ProxyVrRay.write(m,.4,-.3,100,65,o,d));near(o[0],-2);near(o[1],1);near(o[2],5);
            double cx=m[0]*d[0]+m[4]*d[1]+m[8]*d[2],cy=m[1]*d[0]+m[5]*d[1]+m[9]*d[2],cz=m[2]*d[0]+m[6]*d[1]+m[10]*d[2];
            near(cx/(-cz*Math.tan(Math.toRadians(50))),.4);near(cy/(-cz*Math.tan(Math.toRadians(32.5))),-.3);
        }
        check(!ProxyVrRay.write(m,Double.NaN,0,90,60,o,d));check(!ProxyVrRay.write(m,0,0,0,60,o,d));check(!ProxyVrRay.write(m,0,0,90,60,o,o));m[0]=Float.NaN;check(!ProxyVrRay.write(m,0,0,90,60,o,d));
        System.out.println("PASS ProxyVR screen-to-world ray: "+checks+" assertions");
    }
}

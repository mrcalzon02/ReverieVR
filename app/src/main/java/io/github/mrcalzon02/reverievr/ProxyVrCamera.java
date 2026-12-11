package io.github.mrcalzon02.reverievr;

/** Controller-relative pointing and independent mono camera. No phone pose input. */
final class ProxyVrCamera {
    private double[] neutral;
    private double yaw, pitch;
    private long lastFrame = -1;
    private static final long MAX_AGE = 150_000_000L;
    boolean recenter(ControllerSnapshot s, long now) {
        double[] q = pose(s, now);
        if (q == null) return false;
        neutral = q; lastFrame = -1; return true;
    }
    boolean hasNeutral() { return neutral != null; }
    void suspend() { lastFrame = -1; }
    void disconnect() { suspend(); neutral = null; }
    double yaw() { return yaw; }
    double pitch() { return pitch; }
    /** Coordinates relative to calibrated controller orientation, not virtual camera yaw. */
    double[] pointer(ControllerSnapshot s, long now, double horizontalFov, double verticalFov) {
        double[] q = pose(s, now);
        if (neutral == null || q == null || !validFov(horizontalFov) || !validFov(verticalFov)) return null;
        double[] rel = mul(new double[]{-neutral[0],-neutral[1],-neutral[2],neutral[3]},q);
        double x=-2*(rel[0]*rel[2]+rel[1]*rel[3]);
        double y=-2*(rel[1]*rel[2]-rel[0]*rel[3]);
        double z=-(1-2*(rel[0]*rel[0]+rel[1]*rel[1]));
        if (z >= -1e-5) return null; // never scroll from a backward-pointing ray
        return new double[]{clamp(x/(-z*Math.tan(Math.toRadians(horizontalFov/2)))),clamp(y/(-z*Math.tan(Math.toRadians(verticalFov/2))))};
    }
    void frame(ControllerSnapshot s,long now,double hfov,double vfov,ProxyVrEdgeScrollPolicy.Settings settings,boolean active) {
        double[] p = active ? pointer(s,now,hfov,vfov) : null;
        if(p==null || s.touchpadPressed) { suspend(); return; }
        if(lastFrame<0 || now<=lastFrame || now-lastFrame>MAX_AGE) { lastFrame=now; return; }
        double dt=(now-lastFrame)/1e9;lastFrame=now;
        ProxyVrEdgeScrollPolicy.Motion m=ProxyVrEdgeScrollPolicy.advance(settings,yaw,pitch,p[0],p[1],dt,true);
        yaw=m.yawDegrees;pitch=m.pitchDegrees;
    }
    /** Column-major OpenGL center-camera view; yaw positive turns right. */
    float[] view() { return view(false); }
    float[] view(boolean levelForMenu) {
        double a=Math.toRadians(yaw),b=Math.toRadians(levelForMenu ? 0 : pitch),c=Math.cos(a),s=Math.sin(a),d=Math.cos(b),t=Math.sin(b);
        return new float[]{(float)c,(float)(-s*t),(float)(-s*d),0,0,(float)d,(float)-t,0,(float)s,(float)(c*t),(float)(c*d),0,0,0,0,1};
    }
    static float[] projection(double vfov,double aspect,double near,double far) {
        if(!validFov(vfov)||!Double.isFinite(aspect)||aspect<=0||!Double.isFinite(near)||!Double.isFinite(far)||near<=0||far<=near)throw new IllegalArgumentException("projection");
        double f=1/Math.tan(Math.toRadians(vfov/2));
        float[] m={(float)(f/aspect),0,0,0,0,(float)f,0,0,0,0,(float)(-(far+near)/(far-near)),-1,0,0,(float)(-2*far*near/(far-near)),0};
        for(float v:m)if(!Float.isFinite(v))throw new IllegalArgumentException("projection range");
        if(m[0]<=0||m[5]<=0||m[14]>=0)throw new IllegalArgumentException("projection range");return m;
    }
    private static boolean validFov(double f){return Double.isFinite(f)&&f>=10&&f<=160;}
    private static double clamp(double v){return Math.max(-1,Math.min(1,v));}
    private static double[] pose(ControllerSnapshot s,long now){
        if(s==null||s.receivedAtNanos<0||now<s.receivedAtNanos||now-s.receivedAtNanos>MAX_AGE)return null;
        double x=s.orientationX,y=s.orientationY,z=s.orientationZ,w=s.orientationW;
        double n=Math.sqrt(x*x+y*y+z*z+w*w);if(!Double.isFinite(n)||n<0.5||n>1.5)return null;
        return new double[]{x/n,y/n,z/n,w/n};
    }
    private static double[] mul(double[] a,double[] b){return new double[]{a[3]*b[0]+a[0]*b[3]+a[1]*b[2]-a[2]*b[1],a[3]*b[1]-a[0]*b[2]+a[1]*b[3]+a[2]*b[0],a[3]*b[2]+a[0]*b[1]-a[1]*b[0]+a[2]*b[3],a[3]*b[3]-a[0]*b[0]-a[1]*b[1]-a[2]*b[2]};}
}

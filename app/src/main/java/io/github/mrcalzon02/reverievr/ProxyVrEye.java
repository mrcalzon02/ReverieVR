package io.github.mrcalzon02.reverievr;
import com.google.cardboard.sdk.CardboardView;
/** Center eye for the pinned monocular callback; no headset optical transform. */
final class ProxyVrEye extends CardboardView.Eye {
    private final float[] centerView = new float[16];
    private final float[] identity = {1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
    private double verticalFov = 60, aspect = 16.0/9.0;
    ProxyVrEye() {
        super(CardboardView.Eye.MONOCULAR, null);
        System.arraycopy(identity,0,centerView,0,16);
    }
    void configure(double fov, double ratio) { verticalFov=fov; aspect=ratio; }
    @Override public float[] getEyeFromHead() { return identity; }
    @Override public void applyHeadView(float[] headView) { System.arraycopy(headView,0,centerView,0,16); }
    @Override public float[] getEyeView() { return centerView; }
    @Override public float[] getPerspective(float near, float far) {
        return ProxyVrCamera.projection(verticalFov,aspect,near,far);
    }
    @Override public float[] getFieldOfView() {
        double v=Math.toRadians(verticalFov/2);
        float h=(float)Math.atan(aspect*Math.tan(v));
        return new float[]{h,h,(float)v,(float)v};
    }
}

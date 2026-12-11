package io.github.mrcalzon02.reverievr;

/** Unprojects a calibrated screen point through the rigid center-camera view. */
final class ProxyVrRay {
    private ProxyVrRay() {}
    static boolean write(float[] view, double x, double y, double hfov, double vfov,
                         float[] origin, float[] direction) {
        if (view == null || view.length < 16 || origin == null || origin.length < 3
            || direction == null || direction.length < 3 || origin == direction
            || !Double.isFinite(x) || !Double.isFinite(y)
            || !Double.isFinite(hfov) || !Double.isFinite(vfov)
            || hfov < 10 || hfov > 160 || vfov < 10 || vfov > 160) return false;
        for (float v : view) if (!Float.isFinite(v)) return false;
        // For a rigid world-to-camera matrix, inverse rotation is R^T.
        double dx = Math.max(-1,Math.min(1,x))*Math.tan(Math.toRadians(hfov/2));
        double dy = Math.max(-1,Math.min(1,y))*Math.tan(Math.toRadians(vfov/2));
        double wx = view[0]*dx + view[1]*dy - view[2];
        double wy = view[4]*dx + view[5]*dy - view[6];
        double wz = view[8]*dx + view[9]*dy - view[10];
        double n = Math.sqrt(wx*wx+wy*wy+wz*wz);
        if (!Double.isFinite(n) || n < 1e-8) return false;
        float ox = -(view[0]*view[12]+view[1]*view[13]+view[2]*view[14]);
        float oy = -(view[4]*view[12]+view[5]*view[13]+view[6]*view[14]);
        float oz = -(view[8]*view[12]+view[9]*view[13]+view[10]*view[14]);
        if (!Float.isFinite(ox)||!Float.isFinite(oy)||!Float.isFinite(oz)) return false;
        origin[0]=ox; origin[1]=oy; origin[2]=oz;
        direction[0]=(float)(wx/n); direction[1]=(float)(wy/n); direction[2]=(float)(wz/n);
        return true;
    }
}

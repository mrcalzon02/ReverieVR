#ifndef REVERIE_SITKA_PRACTICE_BUILDINGS_H
#define REVERIE_SITKA_PRACTICE_BUILDINGS_H

#include "sitka_shore_geometry.h"

namespace reverie { namespace sitka {

// Authored for the fictional Shingle Bay course. Each wall sits on its own
// solid footprint. Its roof and service awning are overhead scenery.
struct PracticeBuilding {
    const char* id;
    float x, z, width, depth, eaves, yaw;
    bool office;
};
inline constexpr std::array<PracticeBuilding, 2> kPracticeBuildings = {{
    {"practice_office", -5.7f, -6.4f, 5.8f, 6.6f, 2.8f, 0.f, true},
    {"practice_net_loft", -16.f, -2.5f, 6.8f, 9.f, 3.7f, -.68f, false}
}};

inline ShoreFeature PracticeBuildingFootprint(const PracticeBuilding& b) {
    ShoreFeature f;
    f.id = b.id;
    f.material = b.office ? "harbor_shack" : "warehouse";
    f.x = b.x; f.z = b.z;
    f.width = b.width; f.depth = b.depth; f.height = b.eaves; f.yaw = b.yaw;
    return f;
}

inline void AddPracticeBuilding(TerrainMesh& mesh, const PracticeBuilding& b) {
    using Point = std::array<float, 3>;
    using Color = std::array<uint8_t, 3>;
    const float c = std::cos(b.yaw), s = std::sin(b.yaw);
    const auto world = [&](Point p) -> Point {
        return {b.x + p[0]*c - p[2]*s, p[1], b.z + p[0]*s + p[2]*c};
    };
    const auto quad = [&](Point a, Point d, Point e, Point f, Color color) {
        ShoreQuad(mesh, {world(a),world(d),world(e),world(f)}, color);
    };
    const auto tri = [&](Point a, Point d, Point e, Color color) {
        const auto start = static_cast<uint32_t>(mesh.vertices.size());
        for (const auto& point : {world(a),world(d),world(e)})
            ShoreVertex(mesh, point[0], point[1], point[2], color);
        ShoreTriangle(mesh, start, start+1, start+2);
    };
    const float w = b.width*.5f, d = b.depth*.5f, h = b.eaves;
    const float peak = h + (b.office ? 1.15f : 1.8f);
    const float ridge = b.office ? 0.f : -.42f*w;
    const Color front = b.office ? Color{158,79,62} : Color{99,132,127};
    const Color side = b.office ? Color{124,65,54} : Color{80,103,99};
    const Color trim{213,201,168}, wood{111,87,66}, glass{45,68,75};
    const Color roofLight = b.office ? Color{84,107,110} : Color{126,119,104};
    const Color roofDark = b.office ? Color{61,81,88} : Color{93,87,78};
    // Paired walls and unequal slopes give the net loft its offset ridge.
    quad({-w,0,-d},{w,0,-d},{w,h,-d},{-w,h,-d},front);
    quad({-w,0,-d},{-w,0,d},{-w,h,d},{-w,h,-d},side);
    for (float z : {-d,d})
        tri({-w,h,z},{w,h,z},{ridge,peak,z},front);
    const float far = d+.24f;
    // Extend the roof along the same slopes, so the overhang seats on the walls.
    for (float x : {-w,w}) {
        const float edge = std::copysign(w+.21f,x);
        const float edgeY = h - .21f*(peak-h)/std::abs(x-ridge);
        quad({edge,edgeY,-far},{edge,edgeY,far},{ridge,peak,far},{ridge,peak,-far},
             x < 0.f ? roofDark : roofLight);
        for (float z : {-far,far})
            quad({edge,edgeY-.11f,z},{ridge,peak-.11f,z},{ridge,peak,z},{edge,edgeY,z},trim);
    }
    // Cut the paint, glass and timber into each wall plane. A 16-bit depth
    // buffer cannot reliably separate pasted panels at the far berth.
    struct Panel {float left,bottom,right,top; Color color;};
    std::vector<Panel> frontPanels,sidePanels;
    if (b.office) {
        for (float z : {-1.5f,.7f}) {
            sidePanels.push_back({z,.98f,z+1.45f,2.02f,trim});
            sidePanels.push_back({z+.1f,1.08f,z+1.35f,1.92f,glass});
        }
        frontPanels = {
            {-2.25f,.85f,1.03f,2.02f,trim},
            {-2.14f,.96f,.92f,1.91f,glass},
            {-.65f,.96f,-.56f,1.91f,trim},
            {1.47f,.02f,2.37f,2.08f,wood},
            {1.61f,1.21f,2.22f,1.88f,glass}
        };
        quad({-2.36f,.91f,d},{1.12f,.91f,d},{1.12f,.91f,d+.43f},{-2.36f,.91f,d+.43f},trim);
        quad({-w,2.65f,d},{w,2.65f,d},{w,2.36f,d+1.36f},{-w,2.36f,d+1.36f},roofLight);
        quad({-w,2.24f,d+1.36f},{w,2.24f,d+1.36f},
             {w,2.36f,d+1.36f},{-w,2.36f,d+1.36f},trim);
        for (float x : {-w+.18f,w-.18f})
            tri({x,1.88f,d+.02f},{x,2.56f,d+.02f},{x,2.37f,d+1.10f},wood);
        // A striped flotation ring can be recognized at the gangway approach.
        constexpr int sections = 8;
        for (int i=0;i<sections;++i) {
            const auto ring = [&](int corner,float r) -> Point {
                const float a = float(corner)*.78539816f;
                return {1.89f+r*std::cos(a),1.02f+r*std::sin(a),d+.16f};
            };
            quad(ring(i,.31f),ring(i+1,.31f),ring(i+1,.17f),ring(i,.17f),
                 i%2 ? trim : Color{216,107,57});
        }
    } else {
        // Sliding timber doors, their exposed track and a louver under the
        // ridge read as a working shed from across the small practice basin.
        frontPanels.push_back({-2.3f,.04f,2.3f,2.75f,wood});
        for(float x : {-2.2f,-1.47f,-.74f,0.f,.74f,1.47f,2.2f})
            frontPanels.push_back({x-.04f,.06f,x+.04f,2.70f,{79,67,55}});
        frontPanels.push_back({-2.58f,2.76f,2.70f,2.91f,{63,71,70}});
        for(float y : {3.12f,3.34f,3.56f})
            frontPanels.push_back({ridge-.64f,y,ridge+.64f,y+.10f,{52,76,76}});
        for (float z : {-2.9f,-.2f,2.5f})
            sidePanels.push_back({z-1.f,2.15f,z+1.f,2.85f,glass});
    }
    const auto wall = [&](bool facingFront,const std::vector<Panel>& panels) {
        const float extent=facingFront?w:d;
        const Color cladding=facingFront?front:side;
        std::vector<float> rows{0.f,h};
        for(const auto& panel:panels){
            rows.push_back(panel.bottom); rows.push_back(panel.top);
        }
        std::sort(rows.begin(),rows.end());
        rows.erase(std::unique(rows.begin(),rows.end()),rows.end());
        for(size_t i=1;i<rows.size();++i){
            const float low=rows[i-1],high=rows[i],y=(low+high)*.5f;
            std::vector<float> columns{-extent,extent};
            for(const auto& panel:panels){
                if(y<=panel.bottom||y>=panel.top)continue;
                columns.push_back(panel.left); columns.push_back(panel.right);
            }
            std::sort(columns.begin(),columns.end());
            columns.erase(std::unique(columns.begin(),columns.end()),columns.end());
            const auto point = [&](float along,float up) -> Point {
                return facingFront?Point{along,up,d}:Point{w,up,along};
            };
            for(size_t j=1;j<columns.size();++j){
                const float left=columns[j-1],right=columns[j],mid=(left+right)*.5f;
                Color color=cladding;
                for(const auto& panel:panels){
                    if(y>panel.bottom&&y<panel.top&&mid>panel.left&&mid<panel.right)
                        color=panel.color;
                }
                quad(point(left,low),point(right,low),point(right,high),point(left,high),color);
            }
        }
    };
    wall(true,frontPanels);
    wall(false,sidePanels);
}

}} // namespace reverie::sitka
#endif

#include "sitka_shore_detail.h"
#include <cassert>
#include <stdexcept>
#include <string>
using namespace reverie::sitka;
int main(){
    const auto features=ParseShoreLayout(
        "SITKA-SHORE-1\n"
        "P|a_store|storefront|1|7|0,0;16,0;16,4;11,4;11,9;0,9\n"
        "P|b_cannery|cannery|0.5|9|18,0;37,0;37,10;18,10\n"
        "B|c_pier|pier|3|20|0.8|3|18|0.5|0\n"
        "R|d_bridge|bridge_ramp|40|0|2|9|24|0.8|0|4\n"
        "B|e_shack|harbor_shack|10|12|0|2|2|3|0\n");
    TerrainMesh base;
    AppendShoreGeometry(base,features);
    const auto before=base.vertices.size();
    const auto stat=AppendShoreDetails(base,features);
    assert(stat.windows>0 && stat.windows<=32u);
    assert(stat.canopies==1u && stat.plank_seams>0u);
    assert(stat.guardrails==2u && stat.shack_windows==1u);
    assert(base.vertices.size()>before);
    assert(base.indices.size()%3u==0u);
    // Build must be deterministic across context recreation and runs.
    TerrainMesh again;
    AppendShoreGeometry(again,features);
    const auto repeat=AppendShoreDetails(again,features);
    assert(repeat.windows==stat.windows);
    assert(base.indices==again.indices);
    assert(base.vertices.size()==again.vertices.size());
    for(size_t i=0;i<base.vertices.size();++i){
        const auto& a=base.vertices[i],&b=again.vertices[i];
        assert(a.x==b.x&&a.y==b.y&&a.z==b.z);
        assert(a.r==b.r&&a.g==b.g&&a.b==b.b);
    }
    const auto packed=PackTerrainGles2(base);
    assert(!packed.empty());
    // A real source outline remains unchanged: detail only appends vertices.
    assert(features[0].footprint[3].x==11.f);
    assert(features[0].footprint[3].z==4.f);
    // A verified harbor polygon may be drawn, but cannot inherit storefront
    // panes/awnings simply because its source outline is available.
    const auto floats=ParseShoreLayout(
        "SITKA-SHORE-1\n"
        "P|float_actual|pontoon|-.4|.15|0,0;20,0;20,3;14,3;14,5;0,5\n");
    TerrainMesh float_base;
    AppendShoreGeometry(float_base,floats);
    const size_t float_vertices=float_base.vertices.size();
    // Six verified outline corners: six side quads plus four top triangles.
    assert(float_base.indices.size()/3u==16u);
    const auto float_detail=AppendShoreDetails(float_base,floats);
    assert(float_vertices==float_base.vertices.size());
    assert(float_detail.windows==0u&&float_detail.canopies==0u);
    assert(float_detail.guardrails==0u&&float_detail.shack_windows==0u);
    // A long inland wall must not consume every pane before the wall seen
    // from the harbor. Verify each face of a two-storey footprint has glass.
    const auto block=ParseShoreLayout(
        "SITKA-SHORE-1\nP|mapped_block|building|0|8|0,0;22,0;22,28;0,28\n");
    TerrainMesh panes;
    AppendShoreGeometry(panes,block);
    std::array<bool,4> sides{};
    size_t pane_vertices=0;
    for(const auto& p:panes.vertices){
        if(p.r!=44||p.g!=66||p.b!=73)continue;
        ++pane_vertices;
        sides[0]|=p.x==0.f; sides[1]|=p.x==22.f;
        sides[2]|=p.z==0.f; sides[3]|=p.z==28.f;
    }
    assert(pane_vertices<=4*16u&&std::all_of(sides.begin(),sides.end(),[](bool seen){return seen;}));
    // No fabricated facade details on natural rock.
    auto rocks=ParseShoreLayout("SITKA-SHORE-1\nB|rock0|rock|0|0|0|4|4|1|0\n");
    TerrainMesh raw;
    auto none=AppendShoreDetails(raw,rocks);
    assert(raw.vertices.empty()&&none.windows==0u);
    return 0;
}

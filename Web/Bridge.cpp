// Browser bridge for the fleet, 3D game and Midori company. Japan dispatches use the same vehicles.
#include "Engines.h"
#include "Play.h"
#include "Sound.h"
#include <emscripten/bind.h>

namespace {
using namespace rail;
using emscripten::val;
using emscripten::typed_memory_view;

Play play;
std::optional<Play> midori;
Sound sound;
bool ordering = false;

val object(std::initializer_list<std::pair<const char*, val>> fields) {
    auto result = val::object();
    for (auto& field : fields) result.set(field.first, field.second);
    return result;
}

val catalogue() {
    auto models = val::array(), families = val::array();
    for (int i=0; i<fleetSize; ++i) {
        const auto s=preset(Series(i));
        const auto e=estimate(s);
        const auto& p=s.type();
        models.set(i, object({{"code",val(fleet[i].code)}, {"title",val(fleet[i].title)},
                              {"family",val(int(group(Series(i))))},{"cars",val(fleet[i].cars)},
                              {"capacity",val(e.capacity)},{"freight",val(s.freight())},
                              {"price",val(double(e.build))},{"running",val(double(e.running()))},
                              {"length",val(p.length*s.cars+.55*(s.cars-1))},
                              {"mass",val(p.tonnes*s.cars+8)},
                              {"accel",val(p.forceKN*s.cars/(p.tonnes*s.cars+8)-.016)},
                              {"speed",val(fleet[i].speed)}}));
    }
    for (size_t i=0; i<groups.size(); ++i) families.set(i, val(groups[i]));
    return object({{"models",models},{"families",families},
                   {"distance",val(endOfLine)},{"sections",val(lineSections)},{"max",val(maxServices)}});
}

val design(const Spec& s) {
    auto e = estimate(s);
    return object({{"series",val(int(s.series))},{"paint",val(int(s.paint))},{"cars",val(s.cars)},
        {"nose",val(s.noseCm)},{"speed",val(s.speedKmh)},{"freight",val(s.freight())},
        {"steam",val(s.steam())},{"capacity",val(e.capacity)},{"build",val(double(e.build))},
        {"cost",val(double(e.running()))}});
}

val status() {
    auto& c = play.company;
    auto& j = play.game;
    auto towns = val::array(), trains = val::array();
    for (int i=0; i<2; ++i) {
        auto& t = c.towns[i];
        towns.set(i,object({{"name",val(stops[i])},{"waiting",val(t.waiting)},{"goods",val(t.goods)},
                            {"level",val(t.level())},{"traffic",val(double(t.traffic()))}}));
    }
    for (int i=0; i<c.count; ++i) {
        const auto& t = c.trains[i];
        trains.set(i,object({{"design",design(t.design)},{"load",val(t.load)},{"dwell",val(t.dwell)},
            {"destination",val(t.destination())},{"speed",val(t.run.speed*3.6)},
            {"position",val(t.run.position)},{"profit",val(double(t.total.profit()))},
            {"replacement",val(t.replacement ? int(t.replacement->series) : -1)}}));
    }
    return object({
        {"office",val(play.office)},{"editing",val(play.editing())},{"ordering",val(ordering)},
        {"active",val(play.active)},{"focus",val(play.focus)},{"survey",val(play.survey)},
        {"quote",val(double(play.quote()))},{"advice",val(std::string(c.advice()))},
        {"design",design(j.train)},{"prototype",design(play.workshop().train)},
        {"onboard",val(j.onboard)},{"view",val(int(j.view))},{"hint",val(std::string(j.hint()))},{"deck",val(j.deck)},
        {"speed",val(j.run.speed*3.6)},{"position",val(j.run.position)},{"openDoor",val(j.run.open)},
        {"auto",val(j.run.automatic)},{"day",val(c.day())},{"rate",val(c.rate)},{"fare",val(c.fare)},
        {"open",val(c.open)},{"slots",val(c.slots())},{"cash",val(double(c.cash()))},
        {"income",val(double(c.today.sales()))},{"expenses",val(double(c.today.operations))},
        {"riders",val(double(c.today.riders))},{"tonnes",val(double(c.today.tonnes))},
        {"towns",towns},{"trains",trains}
    });
}

bool command(std::string name, int n) {
    auto& c = play.company;
    auto& j = play.game;
    if (play.editing()) {
        if (name=="finish" || name=="cancel") {
            play.finish(name=="finish");
            if (name=="finish") j.home();
            ordering=false;
        } else if (name=="select" && known(Series(n))) play.select(Series(n));
        else return false;
        return true;
    }
    if (name=="manage") play.manage();
    else if (name=="test") play.explore();
    else if (name=="factory" && !play.visiting()) {
        ordering=play.office;
        return play.begin();
    } else if (play.office) {
        if (name=="purchase") return play.purchase();
        if (name=="fare") return c.setFare(c.fare+n);
        if (name=="rate" && n>=0 && n<=3) c.rate=n;
        else if (name=="inspect") play.inspect(n);
        else if (name=="follow") play.follow(n);
        else if (name=="ride" || name=="drive") return play.visit(n,name=="drive");
        else return false;
    } else if (name=="view" && n>=0 && n<=int(View::Trackside)) play.view(View(n));
    else if (name=="action") {
        if (play.visiting()) play.view(j.view==View::Walk?View::Driver:View::Walk);
        else j.action();
    } else if (name=="auto" && j.onboard) {
        if (!play.visiting()) j.run.automatic=!j.run.automatic;
        else if (play.manual) play.control(false);
        else play.view(View::Driver);
    } else if (name=="home" && !play.visiting()) j.home();
    else if (name=="doors" && !play.visiting()) j.doors();
    else if (name=="next" && play.visiting()) return play.visit((play.active+1)%c.count,false);
    else return false;
    return true;
}

// Geometry outlives the temporary Model and any later Wasm memory growth.
val mesh(const Model& model) {
    static_assert(sizeof(Vertex)==8*sizeof(float));
    auto parts = val::array();
    int i=0;
    for (auto& [id,m]:model.meshes) {
        if (m.indices.empty()) continue;
        auto vertices=typed_memory_view(m.vertices.size()*8,reinterpret_cast<const float*>(m.vertices.data()));
        auto indices=typed_memory_view(m.indices.size(),m.indices.data());
        parts.set(i++,object({{"id",val(int(id))},{"vertices",val(vertices).call<val>("slice")},
                              {"indices",val(indices).call<val>("slice")}}));
    }
    return parts;
}

const Spec& spec(int slot) {
    return slot>0 && slot<=play.company.count ? play.company.trains[slot-1].design : play.workshop().train;
}

val surfaces(int slot) {
    auto result=val::array();
    for (int id=0;id<Count;++id) {
        auto s=material(Surface(id),spec(slot));
        result.set(id,object({{"name",val(s.name)},{"rgb",val(s.rgb)},{"metal",val(s.metal)},
            {"rough",val(s.rough)},{"alpha",val(s.alpha)},{"glow",val(s.glow)},{"map",val(s.map)}}));
    }
    return result;
}

val world(std::string kind,int a,int b) {
    if (kind=="station") return mesh(buildStation());
    if (kind=="land" && a>=-1 && a<=8) return mesh(buildLandscape(a));
    if (kind=="town" && a>=0 && a<2 && b>=0 && b<=3) return mesh(buildDistrict(a,b));
    if (kind=="line" && a>=0 && a<maxServices && b>=0 && b<lineSections)
        return mesh(buildServiceSection(a,b));
    return val::array();
}

// Slot zero is the prototype. One through three are the company's trains.
// Only structural changes rebuild meshes. Every frame streams the corresponding
// local matrices in assembly order, including animated steam linkages.
struct Assembly {
    std::array<std::vector<Mechanism>,4> gear;
    std::vector<float> data;
    void frame(Frame f) {
        for (V a:{f.forward,f.left,f.up,f.origin}) {
            data.push_back(float(a.x)); data.push_back(float(a.y)); data.push_back(float(a.z));
            data.push_back(0);
        }
        data.back()=1;
    }
};
std::array<Assembly,maxServices+1> assemblies;

val assemble(int slot) {
    if (slot<0 || slot>play.company.count) return val::array();
    auto& s=spec(slot);
    auto& train=assemblies[slot];
    auto cars=val::array();
    for (int i=0;i<s.cars;++i) {
        Car role=i==0?Car::Lead:i==s.cars-1?Car::Tail:Car::Coach;
        auto& gear=train.gear[i];
        gear=mechanism(s,role);
        auto moving=val::array();
        int index=0;
        for (auto& part:gear) moving.set(index++,mesh(part.mesh()));
        if (!i) moving.set(index++,mesh(buildDoor(s)));
        if (role!=Car::Coach) moving.set(index++,mesh(buildPointer()));
        cars.set(i,object({{"body",mesh(buildCar(s,role))},{"parts",moving}}));
    }
    return cars;
}

val pose(int slot) {
    if (slot<0 || slot>play.company.count) return val::null();
    const auto& s=spec(slot);
    const auto run=slot?play.company.trains[slot-1].run:play.workshop().displayMotion();
    auto& train=assemblies[slot];
    auto& out=train.data;
    out.clear();
    out.push_back(!play.office && play.active==slot-1?play.game.interiorCar():-1);
    out.push_back(float(run.position));
    out.push_back(float(run.speed));
    for (int i=0;i<s.cars;++i) {
        train.frame(carriage(run.position,i,s,slot?serviceOffset(slot-1):0));
        for (auto& part:train.gear[i]) train.frame(part.pose(run.position));
        if (!i) train.frame({doorPosition(s,run.door)});
        if (!i || i==s.cars-1) {
            V dial=speedDial(s,i!=0);
            if (i) dial={-s.length()-dial.x,-dial.y,dial.z};
            double sign=i?-1.:1.,angle=-speedAngle(run.speed);
            train.frame({dial,{sign,0,0},{0,sign*std::cos(angle),std::sin(angle)},
                                  {0,-sign*std::sin(angle),std::cos(angle)}});
        }
    }
    return val(typed_memory_view(out.size(),out.data()));
}

val step(double dt,double forward,double side,bool power,bool brake,double dx,double dy) {
    if (!play.office && (dx || dy)) play.game.look(dx,dy);
    play.tick(dt,{forward,side,power,brake});
    auto cam=play.camera();
    // Platform portrait for the opening screen, leaving space for the route panel.
    if (play.office && !play.company.count && play.survey<0) {
        auto f=play.game.car(0);
        cam={f.point({9,5.9,2.75}),f.point({-5.7,0,2.08}),48};
    }
    static double data[7];
    size_t i=0;
    for (V v:{cam.eye,cam.target}) {data[i++]=v.x;data[i++]=v.y;data[i++]=v.z;}
    data[i]=cam.fov;
    return val(typed_memory_view(7,data));
}

val samples(double rate,bool horn) {
    static float buffer[2048];
    auto& j=play.game;
    for (auto& sample:buffer) sample=sound.sample(rate,j.run.speed,horn,j.train.series);
    return val(typed_memory_view(2048,buffer));
}

// A national dispatch temporarily borrows the 3D railway. Keep all Midori
// state, including the player's workshop, out of its save and motion paths.
bool beginRun(int series,int limit,int load,bool drive) {
    if(midori || !known(Series(series)) || limit<=0 || load<0)return false;
    const auto s=preset(Series(series));
    if(load>estimate(s).capacity)return false;
    midori=play;
    play=Play{};
    play.explore();
    auto& j=play.game;
    j.train=s;
    j.train.speedKmh=std::min(limit,s.speedKmh);
    j.freightTonnes=s.freight()?load:0;
    j.onboard=true;
    j.change(drive?View::Driver:View::Seat);
    j.run.automatic=!drive;
    return true;
}
void endRun() {
    if(midori){play=*midori;midori.reset();}
}
std::string save() {
    const auto& state=midori?*midori:play;
    return state.company.save(state.draft());
}
bool restore(std::string data) {
    return play.office && play.company.ticks==0 && !play.company.open && play.company.load(data,play.game.train);
}
}

EMSCRIPTEN_BINDINGS(dreamrail) {
    using emscripten::function;
    function("catalogue",&catalogue);
    function("beginRun",&beginRun);
    function("endRun",&endRun);
    function("status",&status);
    function("command",&command);
    function("surfaces",&surfaces);
    function("world",&world);
    function("assemble",&assemble);
    function("pose",&pose);
    function("step",&step);
    function("samples",&samples);
    function("save",&save);
    function("restore",&restore);
}

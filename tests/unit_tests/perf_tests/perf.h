#include <cmath>
#include <cstdlib>
#include <random>
#include "PhysicsEngine/Model.h"
#include "PhysicsEngine/PhysicsEngine.h"
#include "Types/Types.h"

namespace Perf {
Kepler3D::u32 metalMaterialId;
Kepler3D::u32 rubberMaterialId;
Kepler3D::u32 woodMaterialId;
std::vector<Kepler3D::u32> materials(16);
std::vector<Kepler3D::u32> walls(6);
std::vector<Kepler3D::u32> spheres(256);

void buildMaterials(Kepler3D::Model* model) {
    Kepler3D::Material metalMaterial(5.f, 0.4f, 0.05f, 0.9f);
    Kepler3D::Material rubberMaterial(0.9f, 0.1f, 0.99f, 0.99f);
    Kepler3D::Material woodMaterial(0.4f, 0.7f, 0.4f, 0.9f);
    metalMaterialId = model->insertMaterial(metalMaterial);
    rubberMaterialId = model->insertMaterial(rubberMaterial);
    woodMaterialId = model->insertMaterial(woodMaterial);
    materials.push_back(metalMaterialId);
    materials.push_back(rubberMaterialId);
    materials.push_back(woodMaterialId);
}

void buildCage(Kepler3D::Model* model) {
    Kepler3D::Transform unit;
    unit.position = Kepler3D::Vector3(0.f, 0.f, 0.f);
    unit.rotation = Kepler3D::Quaternion(0.f, 0.f, 0.f, 1.f);
    unit.scale = Kepler3D::Vector3(1.f, 1.f, 1.f);
    auto& shapeManager = model->accesShapesManager();
    Kepler3D::u32 s1 = shapeManager.insertBox(100.0f, 100.0f, 100.0f, unit);
    Kepler3D::u32 s2 = shapeManager.insertBox(100.0f, 100.0f, 100.0f, unit);
    Kepler3D::u32 s3 = shapeManager.insertBox(100.0f, 100.0f, 100.0f, unit);
    Kepler3D::Transform cage1 = unit;
    cage1.position = Kepler3D::Vector3(-100.f, 0.f, 0.f);
    Kepler3D::Transform cage2 = unit;
    cage2.position = Kepler3D::Vector3(100.f, 0.f, 0.f);
    Kepler3D::u32 id;
    id = model->insertPhysicalObject(s3, metalMaterialId, cage1, true);
    walls.push_back(id);
    id = model->insertPhysicalObject(s3, metalMaterialId, cage2, true);
    walls.push_back(id);

    Kepler3D::Transform cage3 = unit;
    cage3.position = Kepler3D::Vector3(0.f, -100.f, 0.f);
    Kepler3D::Transform cage4 = unit;
    cage4.position = Kepler3D::Vector3(0.f, 100.f, 0.f);
    id = model->insertPhysicalObject(s1, metalMaterialId, cage3, true);
    walls.push_back(id);
    id = model->insertPhysicalObject(s1, metalMaterialId, cage4, true);
    walls.push_back(id);


    Kepler3D::Transform cage5 = unit;
    cage5.position = Kepler3D::Vector3(0.f, 0.f, -100.f);
    Kepler3D::Transform cage6 = unit;
    cage6.position = Kepler3D::Vector3(0.f, 0.f, 100.f);
    id = model->insertPhysicalObject(s2, metalMaterialId, cage5, true);
    walls.push_back(id);
    id = model->insertPhysicalObject(s2, metalMaterialId, cage6, true);
    walls.push_back(id);
}

void buildSpheres(Kepler3D::Model* model) {
    Kepler3D::Transform unit;
    unit.position = Kepler3D::Vector3(0.f, 0.f, 0.f);
    unit.rotation = Kepler3D::Quaternion(0.f, 0.f, 0.f, 1.f);
    unit.scale = Kepler3D::Vector3(1.f, 1.f, 1.f);
    auto& shapeManager = model->accesShapesManager();
    Kepler3D::u32 shape = shapeManager.insertSphere(1.0f, unit);
    Kepler3D::Transform t = unit;
    for (Kepler3D::s32 i = -40; i < 41; i += 20) {
        for (Kepler3D::s32 j = -40; j < 41; j += 20) {
            for (Kepler3D::s32 k = -40; k < 41; k += 20) {
                t.position = Kepler3D::Vector3(static_cast<Kepler3D::real>(i),
                                               static_cast<Kepler3D::real>(j),
                                               static_cast<Kepler3D::real>(k));
                model->insertPhysicalObject(shape, materials[(120 + i + k + j) % 3], t, false);
            }
        }
    }
}

#define UNUSED(x) (void)(x)

class Entropy : public Kepler3D::Force {

public:
    Entropy() {}

    void affected(Kepler3D::PhysicalObject& obj, bool& result) {
        UNUSED(obj);
        result = true;
    }

    void affected(Kepler3D::PhysicalObject* objects, Kepler3D::u32 numObjects, bool* result) {
        UNUSED(objects);
        for (Kepler3D::u32 i = 0; i < numObjects; i++)
            result[i] = true;
    }

    void apply(Kepler3D::PhysicalObject& obj) {
        Kepler3D::Vector3 n = Kepler3D::Vector3(dis(gen), dis(gen), dis(gen));
        n.normalize();
        float f = (float)dis(gen) + 0.5f;
        Kepler3D::Vector3 v = obj.getLinearVelocity();
        float l = v.length();
        float c = 1.f - Kepler3D::Math::Min(l, 1.f);
        Kepler3D::Vector3 v2 = Kepler3D::Vector3(0.f,0.f,0.f);
        if (l != 0.f)
            v2 = v.normal();
        if (l < 70.f)
            obj.setForces(obj.getForces() + v2*f*10.f + Kepler3D::Vector3(c*dis(gen), c*dis(gen), c*dis(gen)));
    }
    void apply(Kepler3D::PhysicalObject* objects, Kepler3D::u32 numObjects) {
        for (Kepler3D::u32 i = 0; i < numObjects; i++) {
            Kepler3D::Vector3 n = Kepler3D::Vector3(dis(gen), dis(gen), dis(gen));
            n.normalize();
            float f = (float)dis(gen);
            Kepler3D::Vector3 v = objects[i].getLinearVelocity();
            float c = 1.f - Kepler3D::Math::Min(v.length(), 1.25f);
            objects[i].setForces(objects[i].getForces() + Kepler3D::Vector3(0.f, 0.f, 10.f));
        }
    }

private:
    static std::random_device rd;  // Will be used to obtain a seed for the random number engine
    static std::mt19937 gen; // Standard mersenne_twister_engine seeded with rd()
    static std::uniform_real_distribution<> dis;
};

std::random_device Entropy::rd;  // Will be used to obtain a seed for the random number engine
std::mt19937 Entropy::gen(Entropy::rd()); // Standard mersenne_twister_engine seeded with rd()
std::uniform_real_distribution<> Entropy::dis(0.0, 1.0);

class Drag : public Kepler3D::Force {

public:
    Drag() {}

    void affected(Kepler3D::PhysicalObject& obj, bool& result) {
        UNUSED(obj);
        result = true;
    }

    void affected(Kepler3D::PhysicalObject* objects, Kepler3D::u32 numObjects, bool* result) {
        UNUSED(objects);
        for (Kepler3D::u32 i = 0; i < numObjects; i++)
            result[i] = true;
    }

    void apply(Kepler3D::PhysicalObject& obj) {
        Kepler3D::Vector3 v = obj.getLinearVelocity() * 0.5f;
        Kepler3D::Vector3 w = obj.getAngularVelocity() * -0.5f;
        obj.setForces(obj.getForces() - v);
        obj.setTorques(obj.getTorques() + w);
    }

    void apply(Kepler3D::PhysicalObject* objects, Kepler3D::u32 numObjects) {
        for (Kepler3D::u32 i = 0; i < numObjects; i++) {
            Kepler3D::Vector3 v = objects[i].getLinearVelocity() * -0.5f;
            Kepler3D::Vector3 w = objects[i].getAngularVelocity() * -0.5f;
            objects[i].setForces(objects[i].getForces() + v);
            objects[i].setTorques(objects[i].getTorques() + w);
        }
    }
};

Entropy entropyForce;
Drag dragForce;

TEST_CASE("Engine Performance", "[Engine]") {
    std::vector<Kepler3D::Vector3> wallPositions(6);
    Kepler3D::PhysicsEngine mainEngine(0);
    mainEngine.start();

    Kepler3D::Model* model = mainEngine.getModel();
    buildMaterials(model);
    buildCage(model);
    buildSpheres(model);
    model->insertGlobalForce(&entropyForce);
    //model->insertGlobalForce(&dragForce);

    for (Kepler3D::u32 i = 0; i < 6; i++) {
        Kepler3D::PhysicalObject* p = model->getPhysicalObject(walls[i]);
        wallPositions[i] = p->getPosition();
    }

    auto lastTime = std::chrono::system_clock::now();

    for (Kepler3D::u32 i = 0; i < 500; i++)
        mainEngine.step(0.05f);

    auto nowTime = std::chrono::system_clock::now();
    std::chrono::duration<double> elapsedTime = nowTime - lastTime;
    double totalTime = (double)elapsedTime.count();
    std::cout << "Total time: " << totalTime << std::endl;

    bool wallsRemainStatic = true;
    for (Kepler3D::u32 i = 0; i < 6; i++) {
        Kepler3D::PhysicalObject* p = model->getPhysicalObject(walls[i]);
        wallsRemainStatic = wallsRemainStatic && (wallPositions[i] == p->getPosition());
    }

    bool ballRemainInside = true;
    Kepler3D::u32 numObjects = model->getPhysicalObjectsSize();
    Kepler3D::AABB area;
    area.setMaxBounds(Kepler3D::Vector3(50.0f,50.0f,50.0f));
    area.setMinBounds(Kepler3D::Vector3(-50.0f,-50.0f,-50.0f));
    for (Kepler3D::u32 i = 0; i < numObjects; i++) {
        Kepler3D::PhysicalObject* p = model->getPhysicalObject(i);
        bool b = area.intersects(p->getBoundingBox());
        ballRemainInside = ballRemainInside && b;
        if (!b) {
            std::cout << "Outside: " << i << std::endl;
            std::cout << "  Position: " << p->getPosition() << std::endl;
        }
    }
    std::cout << "Here: " << std::endl;

    REQUIRE(wallsRemainStatic == true);
    REQUIRE(ballRemainInside == true);
}

} // namespace Perf

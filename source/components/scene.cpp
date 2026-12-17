// Header
#include <terminal/components/scene.hpp>
using namespace terminal::components;

// Libraries

// Constructors
Scene::Scene(const char* path) {
    
}
Scene::~Scene() { }

// Functions
void Scene::Update() {
    for (Entity* ent : entities_) {
        ent->Update();
    }
}
void Scene::Draw() {
    for (Entity* ent : entities_) {
        ent->Draw();
    }
}
// Header
#include <terminal/components/scene.hpp>
using namespace terminal::components;

// Libraries
#include <terminal/assets.hpp>
#include <SDL3/SDL_log.h>
#include <string>

// Constructors
Scene::Scene(const char* path, std::function<Entity*(std::string name)> handle_entity) {
    std::string file = LoadFile(path);
    std::vector<std::string> types;

    // TODO: Parse types

    // TODO: Handle brushes

    for (std::string type : types) {
        Entity* n_ent = handle_entity(type);
        if (!n_ent) {
            SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "Entity type %s unhandled\n", type.c_str());
            continue;
        }
        
        entities_.push_back(n_ent);
    }
}
Scene::~Scene() { }

// Functions
void Scene::Update() {
    for (Entity* ent : entities_) {
        if (!ent) continue;
        ent->Update();
    }
}
void Scene::Draw() {
    for (Entity* ent : entities_) {
        if (!ent) continue;
        ent->Draw();
    }
}

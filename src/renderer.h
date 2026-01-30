#pragma once

#include <SDL2/SDL.h>
#include <cmath>
#include <memory>
#include <vector>

extern SDL_Renderer *gRenderer;

struct Transform {
    SDL_FPoint position{0.0f, 0.0f};
    float rotation = 0.0f; // radians
};

struct Node {
    Transform local;
    SDL_FPoint world_position{0.0f, 0.0f};
    float world_rotation = 0.0f;
    Node *parent = nullptr;
    std::vector<std::unique_ptr<Node>> children;

    template <typename T> T *addChild() {
        auto p = std::make_unique<T>();
        p->parent = this;
        T *ptr = p.get();
        children.emplace_back(std::move(p));
        return ptr;
    }

    // Update world transform recursively
    virtual void updateWorld() {
        if (parent) {
            float s = std::sin(parent->world_rotation);
            float c = std::cos(parent->world_rotation);
            world_position.x =
                parent->world_position.x + (local.position.x * c - local.position.y * s);
            world_position.y =
                parent->world_position.y + (local.position.x * s + local.position.y * c);
            world_rotation = parent->world_rotation + local.rotation;
        } else {
            world_position = local.position;
            world_rotation = local.rotation;
        }

        for (auto &ch : children)
            ch->updateWorld();
    }

    virtual void update() { updateWorld(); }

    virtual void draw() {
        for (auto &ch : children)
            ch->draw();
    }

    virtual ~Node() = default;
};

struct RootNode : Node {};

struct CircleNode : Node {
    float radius = 4.0f;

    void draw() override {
        // draw self as a small filled circle
        if (!gRenderer)
            return;
        const int steps = 16;
        for (int i = 0; i < steps; ++i) {
            float a0 = (2.0f * M_PI * i) / steps;
            float a1 = (2.0f * M_PI * (i + 1)) / steps;
            int x0 = static_cast<int>(std::round(world_position.x + std::cos(a0) * radius));
            int y0 = static_cast<int>(std::round(world_position.y + std::sin(a0) * radius));
            int x1 = static_cast<int>(std::round(world_position.x + std::cos(a1) * radius));
            int y1 = static_cast<int>(std::round(world_position.y + std::sin(a1) * radius));
            SDL_RenderDrawLine(gRenderer, x0, y0, x1, y1);
        }

        // draw children
        Node::draw();
    }
};

struct EdgeNode : Node {
    CircleNode *a = nullptr;
    CircleNode *b = nullptr;

    void draw() override {
        if (!gRenderer)
            return;
        if (a && b) {
            SDL_RenderDrawLine(gRenderer, static_cast<int>(std::round(a->world_position.x)),
                               static_cast<int>(std::round(a->world_position.y)),
                               static_cast<int>(std::round(b->world_position.x)),
                               static_cast<int>(std::round(b->world_position.y)));
        }
        Node::draw();
    }
};

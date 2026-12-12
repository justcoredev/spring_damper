#pragma once

class Scene
{
public:
    const char* name;
    Scene(const char* name) : name(name) {}
    virtual ~Scene() = default;
    virtual void Render() {}
};

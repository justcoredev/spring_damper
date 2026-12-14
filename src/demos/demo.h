#pragma once

class Demo{
public:
    Demo() = default;
    virtual ~Demo() = default;
    // pure virtual. otherwise the linker demands definition, 
    // even though all demos override this method.
    virtual void Update() = 0;
};
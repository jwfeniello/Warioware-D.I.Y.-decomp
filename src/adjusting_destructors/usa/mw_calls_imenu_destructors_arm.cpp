// The IMenuBase RTTI places CDisplayObjectContainer 56 bytes after IScene.
class IScene {
public:
    virtual ~IScene();
    unsigned char fields[52];
};

class CDisplayObjectContainer {
public:
    virtual ~CDisplayObjectContainer();
};

class IMenuBase : public IScene, public CDisplayObjectContainer {
public:
    virtual void method_0203a41c();
    virtual ~IMenuBase();
};

// This empty virtual method is present in the primary retail vtable.
// Defining it emits the secondary destructor entry points in this object.
void IMenuBase::method_0203a41c() {}

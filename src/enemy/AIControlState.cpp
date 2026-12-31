#include <rk_types.h>

namespace Enemy { struct AIControlBase; }
namespace Util {
template<class T> struct State;
template<class T> struct StateSequencer {
    State<T>* current;
    State<T>* next;
    u32 initial[11];
    virtual ~StateSequencer() {}
    virtual void calc();
    bool reset();
    bool setNextState(State<T>*);
    virtual void vf_0x10();
    virtual void vf_0x14();
};
template<class T> struct State {
    virtual ~State() {}
    virtual void enter();
    virtual void calc();
    virtual void leave();
    T* target;
    typedef void (T::*Action)();
    Action onEnter, onCalc, onLeave;
};
}
typedef Enemy::AIControlBase Controller;
namespace Util {
template<> void State<Controller>::enter();
template<> void State<Controller>::calc();
template<> void State<Controller>::leave();
}
typedef Util::State<Controller> State;
typedef Util::StateSequencer<Controller> Sequencer;
struct Method { int words[3]; };
extern "C" {
Method lbl_1_data_19030 = {0, 0x14, 0x34};
Method lbl_1_data_1903C = {0, 0x10, 0x34};
extern Method __ptmf_null;
}
struct Actions {
    void** table;
    Sequencer* target;
    Method onEnter, onCalc, onLeave;
    void set(Sequencer* owner, Method enter, Method calc, Method leave) {
        target = owner;
        onEnter = enter;
        onCalc = calc;
        onLeave = leave;
    }
};

#pragma use_simple_stdpnew on
inline void* operator new(unsigned long, void* p) { return p; }
static inline State* createInitialState(void* storage) {
    return new (storage) State;
}

extern "C" Sequencer* KartAIBase_construct(Sequencer* self) {
    new (self) Sequencer;
    State* initial = createInitialState(self->initial);
    Actions* actions = (Actions*)initial;
    actions->target = 0;
    actions->onEnter = __ptmf_null;
    actions->onCalc = __ptmf_null;
    actions->onLeave = __ptmf_null;
    actions->set(self, lbl_1_data_1903C, lbl_1_data_19030, __ptmf_null);
    self->current = initial;
    self->next = 0;
    return self;
}
namespace Util {
template<> void StateSequencer<Controller>::calc() {
    if (next) {
        current->leave();
        current = next;
        next = 0;
        current->enter();
    }
    current->calc();
}
template<> bool StateSequencer<Controller>::reset() {
    current = (State<Controller>*)initial;
    next = 0;
    return true;
}
}
extern "C" bool AIBase_hasSameActions(Sequencer* self, State* state) { return self->current == state; }
namespace Util {
template<> bool StateSequencer<Controller>::setNextState(State<Controller>* state) {
    next = state;
    return true;
}
}
namespace Util {
template<> void State<Controller>::enter() { if (onEnter) (target->*onEnter)(); }
template<> void State<Controller>::calc() { (target->*onCalc)(); }
template<> void State<Controller>::leave() { if (onLeave) (target->*onLeave)(); }
}

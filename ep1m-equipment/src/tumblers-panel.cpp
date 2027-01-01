#include    "tumblers-panel.h"

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
EP1MTumblersPanel::EP1MTumblersPanel(QObject *parent) : Device(parent)
{

}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
EP1MTumblersPanel::~EP1MTumblersPanel()
{

}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void EP1MTumblersPanel::allowKey(bool allow)
{
    is_key_allowed = allow;
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
bool EP1MTumblersPanel::isKeyAllowed() const
{
    return is_key_allowed;
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void EP1MTumblersPanel::insertKey(bool insert)
{
    insert = insert && is_key_allowed;

    if (insert)
    {
        is_key.set();
    }
    else
    {
        if (!isKeyOn())
        {
            is_key.reset();
        }
    }
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
bool EP1MTumblersPanel::isKey() const
{
    return is_key.getState();
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void EP1MTumblersPanel::setKeyOn(bool state)
{
    if (state)
    {
        if (isKey())
        {
            key_state.set();
        }
    }
    else
    {
        if (isAllTumblersOff())
        {
            key_state.reset();
        }
    }
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
bool EP1MTumblersPanel::isKeyOn() const
{
    return key_state.getState();
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void EP1MTumblersPanel::setTumblerState(size_t tumbler_idx, bool state)
{
    state = state && isKeyOn();
    state ? tumblers[tumbler_idx].set() : tumblers[tumbler_idx].reset();
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
bool EP1MTumblersPanel::getTumblerState(size_t tumbler_index) const
{
    return tumblers[tumbler_index].getState();
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
float EP1MTumblersPanel::getKeyInsertSoundSignal(size_t idx)
{
    return is_key.getSoundSignal(idx);
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
float EP1MTumblersPanel::getKeyTurnSoundSignal(size_t idx)
{
    return key_state.getSoundSignal(idx);
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
float EP1MTumblersPanel::getTumblerSoundSignal(size_t tumbler_idx, size_t idx)
{
    return tumblers[tumbler_idx].getSoundSignal(idx);
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void EP1MTumblersPanel::ode_system(const state_vector_t &Y,
                                   state_vector_t &dYdt,
                                   double t)
{
    (void) Y;
    (void) dYdt;
    (void) t;
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void EP1MTumblersPanel::step(double t, double dt)
{
    (void) t;
    (void) dt;

    // Управление ключом и тумблерами выполняется извне через
    // insertKey()/setKeyOn()/setTumblerState() (источник - IOController).
    // Клавиатурная обработка здесь больше не выполняется.
    if (!isKeyOn())
    {
        for (auto& tumbler : tumblers)
        {
            tumbler.reset();
        }
    }
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
bool EP1MTumblersPanel::isAllTumblersOff() const
{
    for (const auto& tumbler : tumblers)
    {
        if (tumbler.getState())
        {
            return false;
        }
    }

    return true;
}

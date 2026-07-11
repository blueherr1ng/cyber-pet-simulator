#include "pet_engine.hpp"
#include <algorithm>

// constructor, classname :: classname() and then set private fields (?)
Pet::Pet()
{
    hunger = 100; // not hungry, = 0 when hungry
    hunger_timer = 0.0f;
    boredom = 100; // not bored, = 0 when bored af
    boredom_timer = 0.0f;
    cur_state = IDLE; // if time has not yet been configured.
}

// ACCESSORS
// returns the hunger stat
int Pet::getHunger() const
{
    return hunger;
}
// returns the boredom stat
int Pet::getBoredom() const
{
    return boredom;
}
// returns the current state
PetState Pet::getState() const
{
    return cur_state;
}

// MUTATORS
// feeds pet
void Pet::feed()
{
    cur_state = EATING;
    state_timer = 5.0f;
    hunger = 100;
    return;
}
// plays with pet
void Pet::play()
{
    cur_state = PLAYING;
    state_timer = 5.0f;
    boredom += 60;
    if (boredom > 100)
        boredom = 100;
    return;
}
// go to sleep
void Pet::sleep()
{
    cur_state = SLEEPING;
    state_timer = 0.0f;
    return;
}

// wake up
void Pet::wake()
{
    cur_state = IDLE;
    state_timer = 0.0f;
    return;
}

// UPDATOR
void Pet::update(float delta)
{
    if (cur_state == SLEEPING)
    {
        return;
    }

    hunger_timer += delta;
    if (hunger_timer >= 108.0f)
    {
        hunger = std::max(0, hunger - 1);
        hunger_timer = 0.0f;
    }

    boredom_timer += delta;
    if (boredom_timer >= 72.0f)
    {
        boredom = std::max(0, boredom - 1);
        boredom_timer = 0.0f;
    }

    if (cur_state == EATING || cur_state == PLAYING)
    {
        state_timer -= delta;
        if (state_timer <= 0.0f)
        {
            cur_state = IDLE;   // Return to just vibing
            state_timer = 0.0f; // Reset timer anchor
        }
    }
}
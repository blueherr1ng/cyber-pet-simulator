#pragma once

enum PetState
{
    IDLE,
    EATING,
    PLAYING,
    SLEEPING
};

class Pet
{
private:
    int hunger;
    float hunger_timer;
    int boredom;
    float boredom_timer;
    PetState cur_state;
    float state_timer = 0.0f;

public:
    Pet();

    // ACCESSORS
    int getHunger() const;
    int getBoredom() const;
    PetState getState() const;

    // MUTATORS
    //  decrease hunger
    void feed();

    // decrease boredom
    void play();

    // if timer is viable, swap to appropriate state
    // based on time of day, run on auto
    void sleep();

    // if timer is viable, swap to appropriate state
    // based on time of day, run on auto
    void wake();

    // UPDATOR
    void update(float delta);
};

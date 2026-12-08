#include <cuno/test.h>

#include <stddef.h>

#include <collections/container_of.h>

typedef struct Link {
    struct Link *next;
} Link;

typedef struct Enemy {
    int hp;
    double speed;
    Link link;
    char name[16];
} Enemy;

typedef struct Particle {
    Link link;
    float x, y;
} Particle;

cuno_test("recovers the container from a member in the middle") {
    Enemy enemy = {.hp = 30};
    Link *link = &enemy.link;
    Enemy *back = container_of(link, Enemy, link);
    cuno_check_eq(back, &enemy);
    cuno_check_eq(back->hp, 30);
}

cuno_test("recovers the container from the first member") {
    Particle particle = {.x = 1.0f};
    cuno_check_eq(offsetof(Particle, link), 0);
    cuno_check_eq(container_of(&particle.link, Particle, link), &particle);
}

cuno_test("one object can sit in several lists through several links") {
    typedef struct Unit {
        Link alive;
        int id;
        Link selected;
    } Unit;

    Unit unit = {.id = 7};
    cuno_check_eq(container_of(&unit.alive, Unit, alive)->id, 7);
    cuno_check_eq(container_of(&unit.selected, Unit, selected)->id, 7);
}

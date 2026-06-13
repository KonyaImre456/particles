#include <chrono>
#include <iostream>
#include "../include/vec3.h"
#include <vector>
struct Particle {

    Vec3 position;
    Vec3 velocity;
    double mass;

    Particle(Vec3 pos = Vec3(), Vec3 vel = Vec3(), double m = 1.0)
        : position(pos), velocity(vel), mass(m) {}

};


struct ParticleSystem {

    std::vector<Particle> particles;

    void spawn(const Particle& p){

        particles.push_back(p);

    }

    size_t count() const {

        return particles.size();

    }

    void step(double dt) {
    for (auto& p : particles){
        p.position = p.position + p.velocity * dt;
    }

    }
void despawn(size_t index) {
        if (index >= particles.size()) return;
        particles[index] = particles.back();
        particles.pop_back();
    }

};



int main(){

    ParticleSystem sys;

    sys.spawn(Particle(Vec3(0, 0, 0), Vec3(1, 0, -1), 2.0));
    sys.spawn(Particle(Vec3(5, 5, 5), Vec3(0, -1, 0), 1.0));

    std::cout << "particle count" << sys.count() << "\n";

    for (const auto& p : sys.particles) {

        std::cout << "pos " << p.position
                  << " vel " << p.velocity
                  << " mass " << p.mass << "\n";

    }

    double dt = 0.05;

    for (int i = 0; i < 5; i++) {
        sys.step(dt);
        std::cout << "t = " << (i+1)*dt
                  << " pos = " << sys.particles[0].position << "\n";

    }

    for (int i = 0; i < 5; i++){
        sys.spawn(Particle(Vec3(i, 0, 0)));
    }
    std::cout << "before: ";
    for (auto& p : sys.particles) std::cout << p.position.x << " ";
    std::cout << "\n";

    sys.despawn(1);

    std::cout << "after: ";
    for (auto& p : sys.particles) std::cout << p.position.x << " ";
    std::cout << "\n";

    
    const int N = 5000000;

    {
        std::vector<Particle> v;
        v.reserve(N);
        auto start = std::chrono::high_resolution_clock::now();

        for (int i = 0; i < N; i++){
            v.push_back(Particle(Vec3(0, 0, 1)));
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end-start).count();
        std::cout << ms << "\n";
    }

}

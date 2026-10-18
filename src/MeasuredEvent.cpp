#include "MeasuredEvent.h"

MeasuredEvent::MeasuredEvent(int number, EventType type)
    : number_(number), type_(type) {}

void MeasuredEvent::addParticle(const MeasuredParticle& particle) {
    particles_.push_back(particle);
}

int MeasuredEvent::getNumber() const { return number_; }
EventType MeasuredEvent::getEventType() const { return type_; }
const std::vector<MeasuredParticle>& MeasuredEvent::getParticles() const { return particles_; }
#include "PetriNet.h"

int main() {
    PetriNet net;

    auto p1 = net.addPlace("P1", 2);
    auto p2 = net.addPlace("P2", 0);
    auto t1 = net.addTransition("T1");

    net.addInputArc(p1, t1, 2);
    net.addOutputArc(t1, p2, 1);

    net.printMarking();
    net.fire(t1);
    net.printMarking();

    return 0;
}
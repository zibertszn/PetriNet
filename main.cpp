#include "PetriNet.h"

int main() {
    PetriNet net;

    net.addPlace("P1", 2);
    net.addPlace("P2");
    net.addTransition("T1");

    net.addInputArc("P1", "T1", 2);
    net.addOutputArc("T1", "P2");

    net.printMarking();
    net.fire("T1");
    net.printMarking();

    std::cout << net["P2"] << '\n';
}
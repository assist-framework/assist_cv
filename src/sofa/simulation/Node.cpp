#include <sofa/simulation/Node.h>
#include <iostream>
#include <fstream>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <iostream>
#include <fstream>
#include <sofa/core/ObjectFactory.h>
#include <sofa/simulation/Visitor.h>
#include <sofa/core/objectmodel/Event.h>
#include <sofa/simulation/Simulation.h>

namespace sofa {

namespace simulation {

void Node::executeVisitor(simulation::Visitor *v) {
    v->processNodeTopDown(this);
}


}

}

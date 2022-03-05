#pragma once

#include <sofa/core/objectmodel/BaseObject.h>
#include <stdio.h>
#include <iostream>
#include <fstream>
#include <string.h>
#include <vector>
#include <ostream>
#include <iostream>
#include <fstream>
#include <iostream>
#include <fstream>
#include <sofa/core/objectmodel/DataFileName.h>
#include <sofaPort/FlowScene.h>
#include <sofa/core/objectmodel/DataCallback.h>

namespace sofa {

namespace sofaPort {

class GraphComponent : public core::objectmodel::BaseObject {
public:
    SOFA_CLASS(GraphComponent,core::objectmodel::BaseObject);

    Data<FlowScene> d_graph;

    GraphComponent()
    : d_graph( initData(&d_graph, FlowScene(this), "scene", "Graph editor")) {
        d_graph.setGroup("Graph");
    }

    void init() override {
        QFile file(d_graph.getValue().getPath().c_str());
        if (!file.open(QIODevice::ReadOnly)) return;
        d_graph.getValue().loadFromMemory(file.readAll());
    }

};

}

}

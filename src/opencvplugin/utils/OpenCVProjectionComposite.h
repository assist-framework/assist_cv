#pragma once

#include <sofa/core/objectmodel/Event.h>
#include <opencv2/opencv.hpp>
#include <sofa/simulation/AnimateBeginEvent.h>
#include <sofa/simulation/AnimateEndEvent.h>
#include <sofa/simulation/Node.h>
#include <sofa/simulation/Simulation.h>

#include <opencv2/highgui.hpp>

#include <opencvplugin/BaseOpenCVStreamer.h>
#include <opencvplugin/BaseOpenCVViewer.h>
#include <opencvplugin/BaseOpenCVData.h>

namespace sofa {

namespace opencvplugin {

namespace utils {

class OpenCVProjectionComposite : public sofa::core::objectmodel::BaseObject {
public:

    SOFA_CLASS(OpenCVProjectionComposite,sofa::core::objectmodel::BaseObject);

    Data <IntrinsicMatrixData>   d_intrinsicMatrix;
    Data <ExtrinsicMatrixData>   d_extrinsicMatrix;
    Data <ProjectionMatrixData> d_projectionMatrix;
    DataCallback c_callback;

    OpenCVProjectionComposite()
    : d_intrinsicMatrix(initData(&d_intrinsicMatrix,"intrinsicMatrix", "Position of the camera"))
    , d_extrinsicMatrix(initData(&d_extrinsicMatrix,"extrinsicMatrix", "Projection matrix"))
    , d_projectionMatrix(initData(&d_projectionMatrix,"projectionMatrix", "Model view matrix (2D/3D projection)")) {
        c_callback.addInputs({&d_intrinsicMatrix,&d_extrinsicMatrix});
        c_callback.addCallback(std::bind(&OpenCVProjectionComposite::callback,this));

//        d_modelMatrix.setGroup("Input");
//        d_viewMatrix.setGroup("Input");
//        d_zNear.setGroup("Input");
//        d_zFar.setGroup("Input");

//        d_modelViewMatrix.setGroup("Output");
    }

    void callback() {
        ProjectionMatrixData P(d_intrinsicMatrix.getValue(), d_extrinsicMatrix.getValue());
        d_projectionMatrix.setValue(P);
    }





};


} // namespace controller

} // namespace component

} // namespace sofa

#include <assist/opencv/task/utils/OpenCVProjectionComposite.h>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::utils {

OpenCVProjectionComposite::OpenCVProjectionComposite()
    : d_intrinsicMatrix(_init(image::IntrinsicMatrixData{}, "intrinsicMatrix", "Camera intrinsic parameters"))
    , d_extrinsicMatrix(_init(image::ExtrinsicMatrixData{}, "extrinsicMatrix", "Camera pose"))
    , l_extrinsicInput(_init("extrinsicInput", "Optional camera pose supplied by another task"))
    , d_projectionMatrix(_init("projectionMatrix", "Composed 3x4 camera projection")) {
    addInputModification({&d_intrinsicMatrix, &d_extrinsicMatrix, &l_extrinsicInput});
}

OpenCVProjectionComposite::~OpenCVProjectionComposite() {
    auto& policy = get_modification_policy();
    policy.delInput(&d_intrinsicMatrix);
    policy.delInput(&d_extrinsicMatrix);
    policy.delInput(&l_extrinsicInput);
}

void OpenCVProjectionComposite::on_modification(core::TaskEvent_Modification*) { update(); }
void OpenCVProjectionComposite::on_validation(core::TaskEvent_TaskValidation*) { update(); }

void OpenCVProjectionComposite::update() {
    if (!d_projectionMatrix.isConnected()) return;
    d_projectionMatrix.setValue(image::ProjectionMatrixData(
        d_intrinsicMatrix.getValue(),
        l_extrinsicInput.isConnected() ? l_extrinsicInput.getValue() : d_extrinsicMatrix.getValue()));
}

int OpenCVProjectionCompositeClass = core::ObjectFactory::RegisterObject()
    .add<OpenCVProjectionComposite>();

} // namespace assist::opencv::utils

#include <assist/opencv/task/tracker/OpenCV2D3DConverter.h>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv {

OpenCV2D3DConverter::OpenCV2D3DConverter()
    : d_input(_init("input", "Tracked pixel coordinates"))
    , d_transform(_init("transform", "DICOM image-to-patient transform"))
    , d_output(_init(std::vector<Vec3d>{}, "output", "Patient-space points"))
{
    addRequirementsConnected({&d_input, &d_transform});
    addInputModification({&d_input, &d_transform});
}

OpenCV2D3DConverter::~OpenCV2D3DConverter() {
    get_modification_policy().delInput(&d_input);
    get_modification_policy().delInput(&d_transform);
}

void OpenCV2D3DConverter::execute() {
    auto & output = d_output.beginEdit();
    output.clear();
    if (d_input.isConnected() && d_transform.isConnected()) {
        const auto & transform = d_transform.getValue();
        const auto scale = transform.getScale();
        const auto origin = transform.getPos();
        const auto orientation = transform.getOrientation();
        const auto & pixels = d_input.getValue();
        output.reserve(pixels.size());
        for (const auto & pixel : pixels)
            output.push_back(origin + orientation.rotate(Vec3d(pixel[0] * scale[0], pixel[1] * scale[1], 0.0)));
    }
    d_output.endEdit();
}

static int registration = core::ObjectFactory::RegisterObject().add<OpenCV2D3DConverter>();

} // namespace assist::opencv

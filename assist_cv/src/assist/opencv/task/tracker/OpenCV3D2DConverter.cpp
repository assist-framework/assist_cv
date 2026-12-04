#include <assist/opencv/task/tracker/OpenCV3D2DConverter.h>
#include <assist/core/ObjectFactory.h>
#include <algorithm>
#include <cmath>
#include <limits>

namespace assist::opencv {

OpenCV3D2DConverter::OpenCV3D2DConverter()
    : d_input(_init("input", "3D points in world coordinates"))
    , p_points(_init(std::vector<Vec3d>{}, "points", "Constant 3D points when input is not linked"))
    , d_projectionMatrix(_init("projectionMatrix", "Camera projection"))
    , d_output(_init("output", "Projected pixel coordinates")) {
    addRequirementsConnected({&d_projectionMatrix, &d_output});
    addInputModification({&d_input, &p_points, &d_projectionMatrix});
}

OpenCV3D2DConverter::~OpenCV3D2DConverter() {
    auto &policy = get_modification_policy();
    policy.delInput(&d_input);
    policy.delInput(&p_points);
    policy.delInput(&d_projectionMatrix);
}

void OpenCV3D2DConverter::execute() {
    auto &output = d_output.beginEdit();
    output.clear();
    if (d_projectionMatrix.isConnected()) {
        const auto &points = d_input.isConnected() ? d_input.getValue() : p_points.getValue();
        const auto &projection = d_projectionMatrix.getValue();
        output.reserve(points.size());
        for (const auto &point : points)
            output.push_back(projection.get2DFrom3DPosition(point));
    }
    d_output.endEdit();
}

static int registration = core::ObjectFactory::RegisterObject().add<OpenCV3D2DConverter>();

OpenCVPixelQuantizer::OpenCVPixelQuantizer()
    : d_input(_init("input", "Continuous pixel positions"))
    , d_output(_init("output", "Rounded pixel positions")) {
    addRequirementsConnected({&d_input, &d_output});
    addInputModification({&d_input});
}

OpenCVPixelQuantizer::~OpenCVPixelQuantizer() {
    get_modification_policy().delInput(&d_input);
}

void OpenCVPixelQuantizer::execute() {
    const auto& input = d_input.getValue();
    auto& output = d_output.beginEdit();
    output.clear();
    output.reserve(input.size());
    const double low = static_cast<double>(std::numeric_limits<int>::min());
    const double high = static_cast<double>(std::numeric_limits<int>::max());
    for (const auto& pixel : input) {
        if (!std::isfinite(pixel[0]) || !std::isfinite(pixel[1])) continue;
        output.emplace_back(
            static_cast<int>(std::lround(std::clamp(pixel[0], low, high))),
            static_cast<int>(std::lround(std::clamp(pixel[1], low, high))));
    }
    d_output.endEdit();
}

static int pixelQuantizerRegistration = core::ObjectFactory::RegisterObject()
    .add<OpenCVPixelQuantizer>(OpenCVPixelQuantizer::getDescription());

} // namespace assist::opencv

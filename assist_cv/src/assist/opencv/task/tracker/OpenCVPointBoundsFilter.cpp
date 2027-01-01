#include <assist/opencv/task/tracker/OpenCVPointBoundsFilter.h>

#include <assist/core/ObjectFactory.h>

namespace assist::opencv {

OpenCVPointBoundsFilter::OpenCVPointBoundsFilter()
    : d_input(_init("input", "Input 2D contour points"))
    , p_min(_init(Vec2d(0.0, 0.0), "min", "Inclusive lower pixel bounds"))
    , p_max(_init(Vec2d(0.0, 0.0), "max", "Inclusive upper pixel bounds"))
    , d_output(_init(std::vector<Vec2d>{}, "out", "Selected 2D contour points")) {
    addRequirementsConnected({&d_input});
    addInputModification({&d_input, &p_min, &p_max});
}

OpenCVPointBoundsFilter::~OpenCVPointBoundsFilter() {
    get_modification_policy().delInput(&d_input);
    get_modification_policy().delInput(&p_min);
    get_modification_policy().delInput(&p_max);
}

void OpenCVPointBoundsFilter::execute() {
    const auto min = p_min.getValue();
    const auto max = p_max.getValue();
    auto& output = d_output.beginEdit();
    output.clear();
    if (d_input.isConnected() && min[0] <= max[0] && min[1] <= max[1]) {
        for (const auto& point : d_input.getValue()) {
            if (point[0] >= min[0] && point[0] <= max[0] &&
                point[1] >= min[1] && point[1] <= max[1])
                output.push_back(point);
        }
    }
    d_output.endEdit();
}

static int pointBoundsFilterRegistration = core::ObjectFactory::RegisterObject()
    .add<OpenCVPointBoundsFilter>(OpenCVPointBoundsFilter::getDescription());

} // namespace assist::opencv

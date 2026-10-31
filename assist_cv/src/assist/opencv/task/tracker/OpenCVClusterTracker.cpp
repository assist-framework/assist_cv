#include <assist/opencv/task/tracker/OpenCVClusterTracker.h>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv {

OpenCVClusterTracker::OpenCVClusterTracker()
    : d_input(_init("input", "Input contour pixel coordinates"))
    , p_distance(_init(4.0, "distpoint", "Maximum distance to the first point of a cluster"))
    , d_out(_init(std::vector<Vec2d>{}, "out", "Cluster centroid pixel coordinates"))
{
    addRequirementsConnected({&d_input});
    addInputModification({&d_input, &p_distance});
}

OpenCVClusterTracker::~OpenCVClusterTracker() {
    get_modification_policy().delInput(&d_input);
    get_modification_policy().delInput(&p_distance);
}

void OpenCVClusterTracker::execute() {
    struct Cluster { Vec2d first, sum; unsigned count; };
    std::vector<Cluster> clusters;
    if (d_input.isConnected()) {
        for (const auto & point : d_input.getValue()) {
            bool found = false;
            for (auto & cluster : clusters) {
                if ((cluster.first - point).norm() < p_distance.getValue()) {
                    cluster.sum += point;
                    ++cluster.count;
                    found = true;
                    break;
                }
            }
            if (!found) clusters.push_back({point, point, 1});
        }
    }
    auto & output = d_out.beginEdit();
    output.clear();
    output.reserve(clusters.size());
    for (const auto & cluster : clusters) output.push_back(cluster.sum / static_cast<double>(cluster.count));
    d_out.endEdit();
}

static int registration = core::ObjectFactory::RegisterObject().add<OpenCVClusterTracker>();

} // namespace assist::opencv

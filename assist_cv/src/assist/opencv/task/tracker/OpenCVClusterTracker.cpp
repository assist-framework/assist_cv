#include <assist/opencv/task/tracker/OpenCVClusterTracker.h>
#include <assist/core/ObjectFactory.h>

#include <cmath>
#include <limits>
#include <unordered_map>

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
    struct Cell {
        int x;
        int y;
        bool operator==(const Cell& other) const { return x == other.x && y == other.y; }
    };
    struct CellHash {
        std::size_t operator()(const Cell& cell) const {
            const auto x = static_cast<std::size_t>(static_cast<unsigned>(cell.x));
            const auto y = static_cast<std::size_t>(static_cast<unsigned>(cell.y));
            return (x << 32U) ^ y;
        }
    };

    std::vector<Cluster> clusters;
    std::unordered_map<Cell, std::vector<std::size_t>, CellHash> cells;
    const double distance = p_distance.getValue();
    if (d_input.isConnected()) {
        for (const auto & point : d_input.getValue()) {
            std::size_t match = std::numeric_limits<std::size_t>::max();
            Cell pointCell{0, 0};
            if (distance > 0.0 && std::isfinite(distance)) {
                pointCell = Cell{static_cast<int>(std::floor(point[0] / distance)),
                                 static_cast<int>(std::floor(point[1] / distance))};
                // A compatible first point can only be in the current cell or
                // one of its eight neighbours. Select the lowest cluster index
                // to retain the historical first-match rule exactly.
                for (int dy = -1; dy <= 1; ++dy) {
                    for (int dx = -1; dx <= 1; ++dx) {
                        const auto found = cells.find(Cell{pointCell.x + dx, pointCell.y + dy});
                        if (found == cells.end()) continue;
                        for (const std::size_t index : found->second) {
                            if (index < match && (clusters[index].first - point).norm() < distance)
                                match = index;
                        }
                    }
                }
            }
            if (match != std::numeric_limits<std::size_t>::max()) {
                clusters[match].sum += point;
                ++clusters[match].count;
            } else {
                const std::size_t index = clusters.size();
                clusters.push_back({point, point, 1});
                if (distance > 0.0 && std::isfinite(distance))
                    cells[pointCell].push_back(index);
            }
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

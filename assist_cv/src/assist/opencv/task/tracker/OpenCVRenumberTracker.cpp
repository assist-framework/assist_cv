#include <assist/opencv/task/tracker/OpenCVRenumberTracker.h>
#include <assist/core/ObjectFactory.h>

#include <limits>

namespace assist::opencv {

OpenCVRenumberTracker::OpenCVRenumberTracker()
    : d_input(_init("input", "Unordered tracked pixels"))
    , d_init(_init("init", "Tracked seed pixels; the first is used"))
    , d_out(_init(std::vector<Vec2d>{}, "out", "Ordered tracked pixels"))
{
    addRequirementsConnected({&d_input});
    addInputModification({&d_input, &d_init});
}

OpenCVRenumberTracker::~OpenCVRenumberTracker() {
    get_modification_policy().delInput(&d_input);
    get_modification_policy().delInput(&d_init);
}

void OpenCVRenumberTracker::execute() {
    if (!d_input.isConnected() || d_input.getValue().empty()) return;
    auto & output = d_out.beginEdit();
    output.clear();
        const auto & input = d_input.getValue();
            const Vec2d seed = d_init.isConnected() && !d_init.getValue().empty()
                ? d_init.getValue().front() : Vec2d(0.0, 0.0);
            std::vector<bool> used(input.size(), false);
            std::size_t current = 0;
            double distance = std::numeric_limits<double>::max();
            for (std::size_t i = 0; i < input.size(); ++i) {
                const double candidate = (input[i] - seed).norm();
                if (candidate < distance) { current = i; distance = candidate; }
            }
            output.reserve(input.size());
            for (std::size_t i = 0; i < input.size(); ++i) {
                used[current] = true;
                output.push_back(input[current]);
                if (i + 1 == input.size()) break;
                std::size_t next = input.size();
                distance = std::numeric_limits<double>::max();
                for (std::size_t j = 0; j < input.size(); ++j) {
                    if (used[j]) continue;
                    const double candidate = (input[current] - input[j]).norm();
                    if (candidate < distance) { next = j; distance = candidate; }
                }
                current = next;
            }
    d_out.endEdit();
}

static int registration = core::ObjectFactory::RegisterObject().add<OpenCVRenumberTracker>();

} // namespace assist::opencv

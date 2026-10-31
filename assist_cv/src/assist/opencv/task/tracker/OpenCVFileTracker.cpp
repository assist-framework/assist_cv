#include <assist/opencv/task/tracker/OpenCVFileTracker.h>
#include <assist/core/ObjectFactory.h>

#include <fstream>
#include <sstream>
#include <string>

namespace assist::opencv {

OpenCVFileTracker::OpenCVFileTracker()
    : p_filename(_init(core::Filename{}, "filename", "Frame-indexed 2D point file"))
    , p_image_id(_init(0, "imageId", "Current MRI frame index"))
    , p_shift(_init(0, "shift", "Offset applied to the frame index"))
    , d_out(_init(std::vector<Vec2d>{}, "out", "Tracked pixel positions for the selected frame"))
{
    addInputModification({&p_filename, &p_image_id, &p_shift});
}

OpenCVFileTracker::~OpenCVFileTracker() {
    get_modification_policy().delInput(&p_filename);
    get_modification_policy().delInput(&p_image_id);
    get_modification_policy().delInput(&p_shift);
}

void OpenCVFileTracker::execute() {
    const auto filename = p_filename.getValue();
    if (filename.getFullPath() != m_loaded_filename) {
        m_loaded_filename = filename.getFullPath();
        m_frames.clear();
        if (!filename.empty()) {
            std::ifstream input(filename.getFullPath());
            if (!input) {
                serr << "Cannot open tracked points: " << filename.getFullPath() << sendl;
            } else {
                std::string line;
                while (std::getline(input, line)) {
                    std::istringstream values(line);
                    std::vector<Vec2d> points;
                    double x = 0.0, y = 0.0;
                    while (values >> x >> y)
                        points.emplace_back(x, y);
                    m_frames.push_back(std::move(points));
                }
            }
        }
    }
    const int index = p_image_id.getValue() + p_shift.getValue();
    auto & output = d_out.beginEdit();
    output = index >= 0 && static_cast<std::size_t>(index) < m_frames.size()
        ? m_frames[static_cast<std::size_t>(index)] : std::vector<Vec2d>{};
    d_out.endEdit();
}

static int registration = core::ObjectFactory::RegisterObject().add<OpenCVFileTracker>();

} // namespace assist::opencv

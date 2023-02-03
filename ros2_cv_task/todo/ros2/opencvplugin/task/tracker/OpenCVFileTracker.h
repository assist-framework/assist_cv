#include <opencvplugin/BaseOpenCVTracker.h>
#include <ros2/flow/data/DataFileName.h>
#include <ros2/flow/ObjectFactory.h>
#include <fstream>

namespace ros2::opencvplugin::tracker {

class OpenCVFileTracker : public BaseOpenCVTracker {
public:
    Data<flow::Filename> d_file;
    Data<TrackBar> d_imageId;
    Data<int> d_shift;
    DataCallback c_update;

    OpenCVFileTracker()
    : d_file( initData(&d_file, "filename", "File where are stores positions"))
    , d_imageId(initData(&d_imageId, "imageId", "Index of the current image"))
    , d_shift(initData(&d_shift, 0, "shift", "Value applied to the imageId to shift the data")) {
        c_update.addInput(&d_imageId);
        c_update.addCallback(std::bind(&OpenCVFileTracker::update,this));
    }

    /// BaseObject initialization method.
    void init() {
        std::string path = d_file.getValue().getPath();

		//open file
        std::ifstream infile;
        infile.open(path.c_str());

        if (! infile) {
            serr << "Error cannot find the file " << path << sendl;
            return;
        }

        //read through file
        std::string line;
        while (std::getline(infile, line))
        {
            std::string tokenX,tokenY;
            std::stringstream ss(line);

            std::vector<Vector2> pos_i;

            while (ss >> tokenX >> tokenY) {
                std::istringstream dataX(tokenX);
                std::istringstream dataY(tokenY);

                double x,y;

                dataX >> x;
                dataY >> y;

                pos_i.push_back(Vector2(x,y));
            }

            m_positions.push_back(pos_i);
        }

        infile.close();

        update();
    }

    void update() {
        int index = d_imageId.getValue() + d_shift.getValue();
        if (index < 0 || index >= (int) m_positions.size()) d_out.setValue(std::vector<Vector2>());
        else d_out.setValue(m_positions[index]);
    }

private:
    std::vector< std::vector< Vector2 > > m_positions;

};

}

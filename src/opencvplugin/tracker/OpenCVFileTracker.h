#include <opencvplugin/BaseOpenCVTracker.h>
#include <sofa/core/objectmodel/DataFileName.h>
#include <sofa/core/ObjectFactory.h>
#include <fstream>

namespace sofa {

namespace opencvplugin {

namespace tracker {

class OpenCVFileTracker : public BaseOpenCVTracker {
public:
    sofa::core::objectmodel::DataFileName d_file;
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
        std::string path = d_file.getFullPath();

		//open file
        std::ifstream infile;
        infile.open(path.c_str());

        if (! infile) {
            msg_error("OpenCVFileTracker") << "Error cannot find the file " << path;
            return;
        }

        //read through file
        std::string line;
        while (std::getline(infile, line))
        {
            std::string tokenX,tokenY;
            std::stringstream ss(line);

            sofa::type::vector<type::Vector2> pos_i;

            while (ss >> tokenX >> tokenY) {
                std::istringstream dataX(tokenX);
                std::istringstream dataY(tokenY);

                double x,y;

                dataX >> x;
                dataY >> y;

                pos_i.push_back(type::Vector2(x,y));
            }

            m_positions.push_back(pos_i);
        }

        infile.close();

        update();
    }

    void update() {
        int index = d_imageId.getValue() + d_shift.getValue();
        if (index < 0 || index >= (int) m_positions.size()) d_out.setValue(type::vector<type::Vector2>());
        else d_out.setValue(m_positions[index]);
    }

private:
    std::vector< type::vector< type::Vector2 > > m_positions;

};

}

}

}

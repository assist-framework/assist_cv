#include <ros2/flow/helper/Scheduler.h>
#include <ros2/flow/helper/PluginRepository.h>

namespace ros2::cimg {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {

	std::filesystem::path filepathwidget(ros2::flow::helper::PluginRepository::getPluginDirPath() + "/libros2_cv_widget.so");

	if (filepathwidget.empty()) return;
		flow::helper::PluginRepository::load_plugin(filepathwidget);

}

}

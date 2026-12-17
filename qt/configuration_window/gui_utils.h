#pragma once
#include <QStringList>
#include <string>
#include <vector>
#include <dqrobotics_extensions/robot_constraint_editor/vfi_configuration_file_v3.hpp>

namespace gui_utils {
    QStringList vec_to_qstringlist(const std::vector<std::string>& vec);
}
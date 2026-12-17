  
#include "gui_utils.h"

namespace gui_utils
{
QStringList vec_to_qstringlist(const std::vector<std::string>& vec)
{
    QStringList qlist;
    for (const auto& str : vec)
        qlist.append(QString::fromStdString(str));
    return qlist;
}
}
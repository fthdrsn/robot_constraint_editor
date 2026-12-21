  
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


bool set_combobox_items(QComboBox* comboBox, const QStringList& items, const QString& currentText)
{
    QSignalBlocker blocker_set_function(comboBox);
    comboBox->clear();
    comboBox->addItems(items);
    if (comboBox->findText(currentText) != -1) {
        comboBox->setCurrentText(currentText);
        return true; // Successfully set the current text
    }
    return false; // Current text not found in the new items

}
}

/*
#    Copyright (c) 2025 Adorno-Lab
#
#    robot_constraint_editor is free software: you can redistribute it and/or modify
#    it under the terms of the GNU Lesser General Public License as published by
#    the Free Software Foundation, either version 3 of the License, or
#    (at your option) any later version.
#
#    robot_constraint_editor is distributed in the hope that it will be useful,
#    but WITHOUT ANY WARRANTY; without even the implied warranty of
#    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#    GNU Lesser General Public License for more details.
#
#    You should have received a copy of the GNU Lesser General Public License
#    along with robot_constraint_editor.  If not, see <https://www.gnu.org/licenses/>.
#
# ################################################################
#   Minimal Example
#   Author: Juan Jose Quiroz Omana (email: juanjose.quirozomana@manchester.ac.uk)
#
#   Contributors:
#   Author:
#
# ################################################################
*/

#include "yaml_form.h"
#include "./ui_yaml_form.h"
#include <QSyntaxHighlighter>
#include <QRegularExpression>
#include <QTextCharFormat>
#include <QTextDocument>


namespace {
class YamlHighlighter : public QSyntaxHighlighter
{
public:
    using QSyntaxHighlighter::QSyntaxHighlighter;

protected:
    void highlightBlock(const QString& text) override
    {
        static const QRegularExpression title_re(R"(^([A-Za-z_]+):)");  //Start with a word followed by a colon(no space at the beginning)        
        static const QRegularExpression key_re(R"(^\s*-?\s*([A-Za-z_]+):)"); //
        static const QRegularExpression string_re(R"("[^"]*")");
        
        QTextCharFormat title_format;
        title_format.setForeground(QColor("#4f46e5"));
        title_format.setFontWeight(QFont::Bold);

        QTextCharFormat key_format;
        key_format.setForeground(QColor("#1d4ed8"));

        QTextCharFormat string_format;
        string_format.setForeground(QColor("#92400e"));

        QTextCharFormat hyphen_format;
        hyphen_format.setForeground(QColor("#6b7280")); // Set the color for the hyphen

        if (const auto m = title_re.match(text); m.hasMatch())
            setFormat(m.capturedStart(1), m.capturedLength(1), title_format);
        else if (const auto m = key_re.match(text); m.hasMatch())
            setFormat(m.capturedStart(1), m.capturedLength(1), key_format);

        auto it = string_re.globalMatch(text);
        while (it.hasNext()) {
            const auto s = it.next();
            setFormat(s.capturedStart(), s.capturedLength(), string_format);
        }
    }
};
}

/**
 * @brief YamlTextForm::YamlTextForm  ctor of the class
 * @param parent
 * @param rce

 */
YamlTextForm::YamlTextForm(RobotConstraintEditor& rce, QWidget *parent)
    : QWidget{parent}
    , ui{new Ui::YamlTextForm}
    , rce_(rce)
{
    ui->setupUi(this);
    new YamlHighlighter(ui->text_yaml_QPlainTextEdit->document());
    _connect_signal_to_slots();
}

/**
 * @brief YamlTextForm::~YamlTextForm destructor of the class
 */
YamlTextForm::~YamlTextForm()
{
    delete ui;
}

void YamlTextForm::initialize_yaml_text_form()
{  
    //QString yaml_string = QString::fromStdString(rce_.get_document_as_string());

    ui->text_yaml_QPlainTextEdit->setPlainText(QString::fromStdString(rce_.get_document_as_string()));
}


/**
 * @brief YamlTextForm::_connect_signal_to_slots connects the signals to their
 *                                             corresponding slots. This method must be called in the ctor
 *                                             of the class.https://doc.qt.io/qt-6/signalsandslots.html
 */
void YamlTextForm::_connect_signal_to_slots()
{
    
    QObject::connect(ui->apply_yaml_QPushButton, &QPushButton::clicked, this, &YamlTextForm::apply_yaml_button_clicked);

}

void YamlTextForm::apply_yaml_button_clicked()
{
    //Triggered when user clicks the apply YAML button
    //reload_data_inside(QString::fromStdString(robot_entity.name)); //Refreshes the robot entity panel with the data from the newly loaded file
    emit document_changed(); //Emit signal to notify that the document has changed
}

void YamlTextForm::reload_data_inside(const QString& entity_name_to_reload)
{   

    QStringList entity_names= {"Select a robot entity"};
    // entity_names.append(gui_utils::vec_to_qstringlist(rce_.get_robot_entity_names()));
    // gui_utils::set_combobox_items(ui->robot_entity_comboBox, entity_names, entity_name_to_reload);
    // RobotEntityPanel::robot_entity_comboBox_changed(ui->robot_entity_comboBox->currentText());

}
void YamlTextForm::reload_data()
{   
    //Reload the data inside the yaml text form
    initialize_yaml_text_form(); //Refreshes the yaml text form with the data from the newly loaded file
}



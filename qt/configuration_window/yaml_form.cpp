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
#include <QTemporaryFile>
#include <QDir>
#include <memory>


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
    ui->text_yaml_QPlainTextEdit->setReadOnly(true);
    _connect_signal_to_slots();
}

/**
 * @brief YamlTextForm::~YamlTextForm destructor of the class
 */
YamlTextForm::~YamlTextForm()
{
    delete ui;
}

void YamlTextForm::fill_yaml_text_form()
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
    QObject::connect(ui->yaml_enable_checkBox, &QCheckBox::toggled, this, &YamlTextForm::yaml_enable_toggled);

}

void YamlTextForm::apply_yaml_button_clicked()
{
    //Triggered when user clicks the apply YAML button
    // Write the edited text to a temporary file.
    //    The XXXXXX is replaced by random characters, giving a unique name;
    //    the .yaml ending keeps the file recognisable as YAML.
    QTemporaryFile temp_file(QDir::tempPath() + "/vfi_apply_XXXXXX.yaml");
    if (!temp_file.open()) {
        QMessageBox::critical(
            this,
            "Configuration Error",
            "Could not create a temporary file."
        );
        return;
    }
    temp_file.write(ui->text_yaml_QPlainTextEdit->toPlainText().toUtf8());
    temp_file.close();   // closes our handle, but the file stays on disk until temp_file is destroyed

    const std::string path = temp_file.fileName().toStdString();

    try {
        //    If anything is wrong, only these two objects are affected; rce_ is untouched.
        auto test_yaml = std::make_shared<VFIConfigurationFileYaml>();
        RobotConstraintEditor test_editor(test_yaml);
        test_editor.load_data(path);
        test_editor.validate();
        // The text is valid: load it into the real editor.
        rce_.load_data(path);
        emit document_changed();   // all panels reload from the new document

    }
    catch (const std::exception& e) {
          QMessageBox::critical(
                this,
                "Configuration Error",
                QString::fromStdString(e.what())
            );
        return;   // the user's text stays in the editor, so they can fix it
    }

    
}
    
void YamlTextForm::yaml_enable_toggled(bool checked)
{
    //Triggered when user toggles the enable checkbox for robot entity
    if (checked)
    {
        ui->text_yaml_QPlainTextEdit->setReadOnly(false);
    }
    else
    {
        ui->text_yaml_QPlainTextEdit->setReadOnly(true);
    }
}

void YamlTextForm::reload_data()
{   
    //Reload the data inside the yaml text form
    fill_yaml_text_form(); //Refreshes the yaml text form with the data from the newly loaded file
}



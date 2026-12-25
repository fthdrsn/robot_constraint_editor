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

#include "constraint_panel.h"
#include "./ui_constraint_panel.h"


/**
 * @brief ConstraintPanel::ConstraintPanel  ctor of the class
 * @param parent
 * @param rce

 */
ConstraintPanel::ConstraintPanel(RobotConstraintEditor& rce, QWidget *parent)
    : QWidget{parent}
    , ui{new Ui::ConstraintPanel}
    , rce_(rce)
{
    ui->setupUi(this);
    constraint_info_form_ = new ConstraintInfoForm(rce_, this);
    ui->constraintEntityVerticalLayout->insertWidget(2, constraint_info_form_);
    ui->constraint_enable_checkBox->setVisible(false);
    constraint_enable_toggled(false);
    _connect_signal_to_slots();

}

/**
 * @brief ConstraintPanel::~ConstraintPanel destructor of the class
 */
ConstraintPanel::~ConstraintPanel()
{
    delete ui;
}

/**
 * @brief ConstraintPanel::_connect_signal_to_slots connects the signals to their
 *                                             corresponding slots. This method must be called in the ctor
 *                                             of the class.https://doc.qt.io/qt-6/signalsandslots.html
 */
void ConstraintPanel::_connect_signal_to_slots()
{
    QObject::connect(ui->constraint_comboBox, &QComboBox::currentTextChanged, this, &ConstraintPanel::constraint_comboBox_changed);
    QObject::connect(ui->constraint_enable_checkBox, &QCheckBox::toggled, this, &ConstraintPanel::constraint_enable_toggled);
    QObject::connect(ui->constraint_replaceQPushButton, &QPushButton::clicked, this, &ConstraintPanel::constraint_replace_button_clicked);
    QObject::connect(ui->constraint_deleteQPushButton, &QPushButton::clicked, this, &ConstraintPanel::constraint_delete_button_clicked);
    QObject::connect(ui->constraint_addQPushButton, &QPushButton::clicked, this, &ConstraintPanel::constraint_add_button_clicked);

}


void ConstraintPanel::constraint_comboBox_changed(QString constraint_tag)
{   
    init_constraint_panel();

    if (constraint_tag == "Select a constraint")
        return;

    const auto* vfi_ptr = rce_.find_constraint(constraint_tag.toStdString()); //Find the constraint in the document and fill the GUI fields with its data
    if (!vfi_ptr) 
    {   
        std::cerr << "Constraint with tag '" << constraint_tag.toStdString() << "' not found." << std::endl;
        return; // If the constraint is not found, exit the function
    }
     constraint_info_form_->setVisible(true);
     ui->constraint_enable_checkBox->setVisible(true);
     constraint_info_form_->set_constraint(*vfi_ptr); //Fill the GUI fields with the data from the selected constraint
    
}

void ConstraintPanel::constraint_enable_toggled(bool checked)
{
    ui->constraint_replace_deleteQwidget->setVisible(checked);
    constraint_info_form_->set_editable(checked);
}

void ConstraintPanel::reload_data_inside(const QString& constraint_tag_to_reload)
{   
    QStringList constraint_tags = {"Select a constraint"};
    constraint_tags.append(gui_utils::vec_to_qstringlist(rce_.get_constraint_tags()));
    gui_utils::set_combobox_items(ui->constraint_comboBox, constraint_tags, constraint_tag_to_reload);
    ConstraintPanel::constraint_comboBox_changed(ui->constraint_comboBox->currentText());
}

void ConstraintPanel::reload_data()
{   
    reload_data_inside(ui->constraint_comboBox->currentText());
}

void ConstraintPanel::constraint_replace_button_clicked()
{
    VFIConfigurationFile::DataV3 constraint_data = constraint_info_form_->get_constraint();
        //Triggered when user clicks the replace button for constraint
    QString constraint_tag = ui->constraint_comboBox->currentText();
    const auto backup = rce_.get_document();   // a copy of the current state
    try{
        rce_.replace_data(constraint_tag.toStdString(), constraint_data);
        rce_.validate();                       // check the result
    }
    catch(const std::exception& e){
    QMessageBox::critical(
        this,
        "Configuration Error",
        QString::fromStdString(e.what())
    );
    rce_.set_document(backup);             // undo: put the old document back
    reload_data_inside(constraint_tag); //Refreshes the config file and updates the GUI fields accordingly
    return;}

std::string updated_tag = std::visit([](const auto& arg) { return arg.tag; }, constraint_data);
reload_data_inside(QString::fromStdString(updated_tag)); //Refreshes the config file and updates the GUI fields accordingly
emit document_changed(); //Emit signal to notify that the document has changed
    
}
void ConstraintPanel::constraint_delete_button_clicked()
{
    //Triggered when user clicks the delete button for constraint
    QString constraint_tag = ui->constraint_comboBox->currentText();

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Delete Constraint",
        "Are you sure you want to delete the constraint '" + constraint_tag + "'?",
        QMessageBox::Yes | QMessageBox::No
    );
    if (reply == QMessageBox::Yes) {
    
    try{
        rce_.remove_data(constraint_tag.toStdString());
        reload_data_inside(QString("Select a constraint")); //Refreshes the config file and updates the GUI fields accordingly
        emit document_changed(); //Emit signal to notify that the document has changed
    }
    catch(const std::exception& e){
        QMessageBox::critical(
            this,
            "Configuration Error",
            QString::fromStdString(e.what())
        );
    }
    
    }
}

void ConstraintPanel::init_constraint_panel()
{
    constraint_info_form_->setVisible(false);
    ui->constraint_enable_checkBox->setVisible(false);
    ui->constraint_enable_checkBox->setChecked(false);
}

void ConstraintPanel::constraint_add_button_clicked()
{
    //Triggered when user clicks the add button for constraint
    const auto backup = rce_.get_document();   // a copy of the current state
    AddConstraintDialog dialog(rce_, this);
    if (dialog.exec() == QDialog::Accepted) {
        try {
            VFIConfigurationFile::DataV3 new_constraint = dialog.get_constraint_data();
            rce_.add_data(new_constraint);
            rce_.validate();                       // check the result
            std::string new_tag = std::visit([](const auto& arg) { return arg.tag; }, new_constraint);
            reload_data_inside(QString::fromStdString(new_tag)); //Refreshes the config file and updates the GUI fields accordingly
            emit document_changed(); //Emit signal to notify that the document has changed
        } catch (const std::exception& e) {
            QMessageBox::critical(
                this,
                "Configuration Error",
                QString::fromStdString(e.what())
            );
            rce_.set_document(backup);             // undo: put the old document back
        }
    }
}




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

#include "robot_entity_panel.h"
#include "./ui_robot_entity_panel.h"



/**
 * @brief RobotEntityPanel::RobotEntityPanel  ctor of the class
 * @param parent
 * @param rce

 */
RobotEntityPanel::RobotEntityPanel(RobotConstraintEditor& rce, QWidget *parent)
    : QWidget{parent}
    , ui{new Ui::RobotEntityPanel}
    , rce_(rce)
{
    ui->setupUi(this);
    robot_entity_info_form_ = new RobotEntityInfoForm(this);
    ui->robotEntityVerticalLayout->insertWidget(2, robot_entity_info_form_);
    ui->robot_entity_enable_checkBox->setVisible(false);
    robot_entity_enable_toggled(false);
    //Disable the content of the robot entity, environment entity and constraint group boxes until the user enables them
 
    _connect_signal_to_slots();
}

/**
 * @brief RobotEntityPanel::~RobotEntityPanel destructor of the class
 */
RobotEntityPanel::~RobotEntityPanel()
{
    delete ui;
    delete robot_entity_info_form_;
}

/**
 * @brief RobotEntityPanel::_connect_signal_to_slots connects the signals to their
 *                                             corresponding slots. This method must be called in the ctor
 *                                             of the class.https://doc.qt.io/qt-6/signalsandslots.html
 */
void RobotEntityPanel::_connect_signal_to_slots()
{
    
    QObject::connect(ui->robot_entity_comboBox, &QComboBox::currentTextChanged, this, &RobotEntityPanel::robot_entity_comboBox_changed);
    QObject::connect(ui->robot_entity_enable_checkBox, &QCheckBox::toggled, this, &RobotEntityPanel::robot_entity_enable_toggled);
    QObject::connect(ui->robot_entity_replaceQPushButton, &QPushButton::clicked, this, &RobotEntityPanel::robot_entity_replace_button_clicked);
    QObject::connect(ui->robot_entity_deleteQPushButton, &QPushButton::clicked, this, &RobotEntityPanel::robot_entity_delete_button_clicked);
    QObject::connect(ui->robot_entity_addQPushButton, &QPushButton::clicked, this, &RobotEntityPanel::robot_entity_add_button_clicked);

}

void RobotEntityPanel::robot_entity_comboBox_changed(QString entity_name)
{   //User selected a robot entity from the comboobx
    if (entity_name == "Select a robot entity") {
        robot_entity_info_form_->setVisible(false);
        ui->robot_entity_enable_checkBox->setVisible(false);
        ui->robot_entity_enable_checkBox->setChecked(false);
        return;
    }
    const VFIConfigurationFile::ROBOT_ENTITY* robot_entity = rce_.find_robot_entity(entity_name.toStdString());
    if (!robot_entity) {
        robot_entity_info_form_->setVisible(false);
        ui->robot_entity_enable_checkBox->setVisible(false);
        ui->robot_entity_enable_checkBox->setChecked(false);
        return;
    }
    robot_entity_info_form_->setVisible(true);
    ui->robot_entity_enable_checkBox->setVisible(true);
    robot_entity_info_form_->set_entity_data(*robot_entity);
}

void RobotEntityPanel::robot_entity_enable_toggled(bool checked)
{
    robot_entity_info_form_->set_editable(checked);
    ui->robot_entity_replace_deleteQwidget->setVisible(checked);
}

void RobotEntityPanel::robot_entity_replace_button_clicked()
{
    //Triggered when user clicks the replace button for robot entity
    QString entity_name = ui->robot_entity_comboBox->currentText();

    //Create a new robot entity object and fill it with the data from the GUI fields
    VFIConfigurationFile::ROBOT_ENTITY robot_entity= robot_entity_info_form_->get_entity_data();
  
    // First create a backup of the current document in case validation fails
    const auto backup = rce_.get_document();
    try{
    // Replace the robot entity in the document with the new data
    // Validate the document after replacing the robot entity
    rce_.replace_robot_entity(entity_name.toStdString(), robot_entity);
    rce_.validate(); // Validate the document after replacing the robot entity
    }
    catch(const std::exception& e){
        QMessageBox::critical(
            this,
            "Configuration Error",
            QString::fromStdString(e.what())
        );
        // Restore the backup if validation fails
        rce_.set_document(backup);
        reload_data_inside(entity_name); //Refreshes the robot entity panel with the data from the newly loaded file
        return;
    }

    reload_data_inside(QString::fromStdString(robot_entity.name)); //Refreshes the robot entity panel with the data from the newly loaded file
    emit document_changed(); //Emit signal to notify that the document has changed
}

void RobotEntityPanel::robot_entity_delete_button_clicked()
{
        //Triggered when user clicks the delete button for robot entity. Note that if the robot entity is used in any constraint, 
        //it will not be deleted and an error message will be shown to the user.
        QString robot_entity_name = ui->robot_entity_comboBox->currentText();
        QMessageBox::StandardButton reply = QMessageBox::question(
            this,
            "Delete Robot Entity",
            "Are you sure you want to delete the robot entity '" + robot_entity_name + "'?",
            QMessageBox::Yes | QMessageBox::No
        );
        if (reply == QMessageBox::Yes) {
        //Triggered when user clicks the delete button for environment entity. Note that if the environment entity is used in any constraint, 
        //it will not be deleted and an error message will be shown to the user.
        try{
            rce_.remove_entity(robot_entity_name.toStdString());
        }
        catch(const std::exception& e){
            QMessageBox::critical(
                this,
                "Configuration Error",
                QString::fromStdString(e.what())
            );

            return;
        }   
            reload_data_inside(QString("Select a robot entity")); //Refreshes the robot entity panel with the data from the newly loaded file
            emit document_changed(); //Emit signal to notify that the document has changed
        }
}



void RobotEntityPanel::reload_data_inside(const QString& entity_name_to_reload)
{   

    QStringList entity_names= {"Select a robot entity"};
    entity_names.append(gui_utils::vec_to_qstringlist(rce_.get_robot_entity_names()));
    gui_utils::set_combobox_items(ui->robot_entity_comboBox, entity_names, entity_name_to_reload);
    RobotEntityPanel::robot_entity_comboBox_changed(ui->robot_entity_comboBox->currentText());

}
void RobotEntityPanel::reload_data()
{   
    reload_data_inside(ui->robot_entity_comboBox->currentText());
}

void RobotEntityPanel::robot_entity_add_button_clicked(){
    
    auto backup = rce_.get_document();   // a copy of the current state
    AddRobotEntityDialog dialog(this);
    while (dialog.exec() == QDialog::Accepted) {
        try {
            const auto new_entity = dialog.get_entity_data();
            rce_.add_robot_entity(new_entity);
            rce_.validate();                       // check the result
            reload_data_inside(QString::fromStdString(new_entity.name));
            emit document_changed();
            return;                       // success: leave the loop and the function
        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Configuration Error", QString::fromStdString(e.what()));
            rce_.set_document(backup);             // undo: put the old document back
            // no return: the loop calls exec() again, and the dialog still holds the user's values
        }
    }

}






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
    , ATTACHED_DIRECTIONS(gui_utils::vec_to_qstringlist(VFIConfigurationFileV3::get_valid_attached_directions()))
{
    ui->setupUi(this);

    ui->robot_entity_enable_checkBox->setVisible(false);
    ui->robot_entity_enable_checkBox->setChecked(false);
    //Disable the content of the robot entity, environment entity and constraint group boxes until the user enables them
    robot_entity_enable_toggled(false);
    fill_fixed_comboboxes();
    _connect_signal_to_slots();
}

/**
 * @brief RobotEntityPanel::~RobotEntityPanel destructor of the class
 */
RobotEntityPanel::~RobotEntityPanel()
{
    delete ui;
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

}

void RobotEntityPanel::fill_fixed_comboboxes()
{
    gui_utils::set_combobox_items(ui->robot_entity_attached_direction_comboBox, ATTACHED_DIRECTIONS, {});
}

void RobotEntityPanel::robot_entity_comboBox_changed(QString entity_name)
{   //User selected a robot entity from the comboobx
    if (entity_name == "Select a robot entity") {
        ui->robot_entityInfoGroupBox->setVisible(false);
        ui->robot_entity_enable_checkBox->setVisible(false);
        ui->robot_entity_enable_checkBox->setChecked(false);
        return;
    }
    const VFIConfigurationFile::ROBOT_ENTITY* robot_entity = rce_.find_robot_entity(entity_name.toStdString());
    if (!robot_entity) {
        ui->robot_entityInfoGroupBox->setVisible(false);
        ui->robot_entity_enable_checkBox->setVisible(false);
        ui->robot_entity_enable_checkBox->setChecked(false);
        return;
    }
    ui->robot_entityInfoGroupBox->setVisible(true);
    ui->robot_entity_enable_checkBox->setVisible(true);
    ui->robot_entity_name_lineEdit->setText(QString::fromStdString(robot_entity->name));
    ui->robot_entity_robot_index_spinBox->setValue(robot_entity->robot_index);
    ui->robot_entity_joint_index_spinBox->setValue(robot_entity->joint_index);
    ui->robot_entity_translation_x_doubleSpinBox->setValue(robot_entity->offset.translation[0]);
    ui->robot_entity_translation_y_doubleSpinBox->setValue(robot_entity->offset.translation[1]);
    ui->robot_entity_translation_z_doubleSpinBox->setValue(robot_entity->offset.translation[2]);
    ui->robot_entity_rotation_w_doubleSpinBox->setValue(robot_entity->offset.rotation[0]);
    ui->robot_entity_rotation_x_doubleSpinBox->setValue(robot_entity->offset.rotation[1]);
    ui->robot_entity_rotation_y_doubleSpinBox->setValue(robot_entity->offset.rotation[2]);
    ui->robot_entity_rotation_z_doubleSpinBox->setValue(robot_entity->offset.rotation[3]);
    ui->robot_entity_attached_direction_comboBox->setCurrentText(QString::fromStdString(robot_entity->attached_direction));
}

void RobotEntityPanel::robot_entity_enable_toggled(bool checked)
{
    ui->robot_entityInfoGroupBox->setEnabled(checked);
    ui->robot_entity_replace_deleteQwidget->setVisible(checked);
}

void RobotEntityPanel::robot_entity_replace_button_clicked()
{
    //Triggered when user clicks the replace button for robot entity
    QString entity_name = ui->robot_entity_comboBox->currentText();

    //Create a new robot entity object and fill it with the data from the GUI fields
    VFIConfigurationFile::ROBOT_ENTITY robot_entity;
    robot_entity.name = ui->robot_entity_name_lineEdit->text().toStdString();
    robot_entity.robot_index = ui->robot_entity_robot_index_spinBox->value();
    robot_entity.joint_index = ui->robot_entity_joint_index_spinBox->value();
    robot_entity.offset.translation[0] = ui->robot_entity_translation_x_doubleSpinBox->value();
    robot_entity.offset.translation[1] = ui->robot_entity_translation_y_doubleSpinBox->value();
    robot_entity.offset.translation[2] = ui->robot_entity_translation_z_doubleSpinBox->value();
    robot_entity.offset.rotation[0] = ui->robot_entity_rotation_w_doubleSpinBox->value();
    robot_entity.offset.rotation[1] = ui->robot_entity_rotation_x_doubleSpinBox->value();
    robot_entity.offset.rotation[2] = ui->robot_entity_rotation_y_doubleSpinBox->value();
    robot_entity.offset.rotation[3] = ui->robot_entity_rotation_z_doubleSpinBox->value();
    robot_entity.attached_direction = ui->robot_entity_attached_direction_comboBox->currentText().toStdString();
    // Use the rce_ to update the robot entity in the document
    try{

    rce_.replace_robot_entity(entity_name.toStdString(), robot_entity);

    }
    catch(const std::exception& e){
       QMessageBox::critical(
            this,
            "Configuration Error",
            QString::fromStdString(e.what())
        );
        reload_data_inside(entity_name); //Refreshes the robot entity panel with the data from the newly loaded file
    }
    reload_data_inside(ui->robot_entity_name_lineEdit->text()); //Refreshes the robot entity panel with the data from the newly loaded file
    document_changed(); //Emit signal to notify that the document has changed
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
            document_changed(); //Emit signal to notify that the document has changed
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






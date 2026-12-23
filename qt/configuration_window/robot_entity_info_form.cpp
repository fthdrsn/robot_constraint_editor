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

#include "robot_entity_info_form.h"
#include "./ui_robot_entity_info_form.h"



/**
 * @brief RobotEntityInfoForm::RobotEntityInfoForm  ctor of the class
 * @param parent

 */
RobotEntityInfoForm::RobotEntityInfoForm(QWidget *parent)
    : QWidget{parent}
    , ui{new Ui::RobotEntityInfoForm}
    , ATTACHED_DIRECTIONS(gui_utils::vec_to_qstringlist(VFIConfigurationFileV3::get_valid_attached_directions()))
{
    ui->setupUi(this);
    pose_data_form_ = new PoseDataForm(this);
    ui->robotEntityInfoFormLayout->insertRow(3, pose_data_form_);
    fill_fixed_comboboxes();
}

 /**
 * @brief RobotEntityInfoForm::~RobotEntityInfoForm destructor of the class
 */
RobotEntityInfoForm::~RobotEntityInfoForm()
{
    delete ui;
}

void RobotEntityInfoForm::fill_fixed_comboboxes()
{
    gui_utils::set_combobox_items(ui->robot_entity_attached_direction_comboBox, ATTACHED_DIRECTIONS, {});
}

void RobotEntityInfoForm::set_entity_data(const VFIConfigurationFile::ROBOT_ENTITY& robot_entity)
{   
    ui->robot_entity_name_lineEdit->setText(QString::fromStdString(robot_entity.name));
    ui->robot_entity_robot_index_spinBox->setValue(robot_entity.robot_index);
    ui->robot_entity_joint_index_spinBox->setValue(robot_entity.joint_index);
    pose_data_form_->set_pose_data(robot_entity.offset);
    ui->robot_entity_attached_direction_comboBox->setCurrentText(QString::fromStdString(robot_entity.attached_direction));
}

 VFIConfigurationFile::ROBOT_ENTITY RobotEntityInfoForm::get_entity_data() const
{
    VFIConfigurationFile::ROBOT_ENTITY robot_entity;
    robot_entity.name = ui->robot_entity_name_lineEdit->text().toStdString();
    robot_entity.robot_index = ui->robot_entity_robot_index_spinBox->value();
    robot_entity.joint_index = ui->robot_entity_joint_index_spinBox->value();
    robot_entity.offset = pose_data_form_->get_pose_data();
    robot_entity.attached_direction = ui->robot_entity_attached_direction_comboBox->currentText().toStdString();

    return robot_entity;
}


void RobotEntityInfoForm::set_editable(bool checked){
    ui->robot_entityInfoGroupBox->setEnabled(checked);
}

void RobotEntityInfoForm::clear()
{
    ui->robot_entity_name_lineEdit->clear();
    ui->robot_entity_robot_index_spinBox->setValue(1);
    ui->robot_entity_joint_index_spinBox->setValue(0);
    pose_data_form_->clear();
    ui->robot_entity_attached_direction_comboBox->setCurrentIndex(0);
}












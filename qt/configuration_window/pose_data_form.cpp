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

#include "pose_data_form.h"
#include "./ui_pose_data_form.h"



/**
 * @brief PoseDataForm::PoseDataForm  ctor of the class
 * @param parent

 */
PoseDataForm::PoseDataForm(QWidget *parent)
    : QWidget{parent}
    , ui{new Ui::PoseDataForm}
{
    ui->setupUi(this);
    
}

 /**
 * @brief PoseDataForm::~PoseDataForm destructor of the class
 */
PoseDataForm::~PoseDataForm()
{
    delete ui;
}



void PoseDataForm::set_pose_data(const VFIConfigurationFile::POSE& pose_data)
{
    ui->translation_x_doubleSpinBox->setValue(pose_data.translation[0]);
    ui->translation_y_doubleSpinBox->setValue(pose_data.translation[1]);
    ui->translation_z_doubleSpinBox->setValue(pose_data.translation[2]);
    ui->rotation_w_doubleSpinBox->setValue(pose_data.rotation[0]);
    ui->rotation_x_doubleSpinBox->setValue(pose_data.rotation[1]);
    ui->rotation_y_doubleSpinBox->setValue(pose_data.rotation[2]);
    ui->rotation_z_doubleSpinBox->setValue(pose_data.rotation[3]);

}

VFIConfigurationFile::POSE PoseDataForm::get_pose_data() const
{
    VFIConfigurationFile::POSE pose_data;
   
    pose_data.translation[0] = ui->translation_x_doubleSpinBox->value();
    pose_data.translation[1] = ui->translation_y_doubleSpinBox->value();
    pose_data.translation[2] = ui->translation_z_doubleSpinBox->value();
    pose_data.rotation[0] = ui->rotation_w_doubleSpinBox->value();
    pose_data.rotation[1] = ui->rotation_x_doubleSpinBox->value();
    pose_data.rotation[2] = ui->rotation_y_doubleSpinBox->value();
    pose_data.rotation[3] = ui->rotation_z_doubleSpinBox->value();

    return pose_data;
}

 VFIConfigurationFile::POSE PoseDataForm::get_default_pose_data()
{
    VFIConfigurationFile::POSE pose{};     // {} sets every number to 0
    pose.rotation = {1.0, 0.0, 0.0, 0.0};  // identity rotation: w = 1
    return pose;
}

void PoseDataForm::clear()
{
    set_pose_data(get_default_pose_data());
}











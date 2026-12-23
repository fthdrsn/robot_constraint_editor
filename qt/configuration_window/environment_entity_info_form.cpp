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

#include "environment_entity_info_form.h"
#include "./ui_environment_entity_info_form.h"



/**
 * @brief EnvironmentEntityInfoForm::EnvironmentEntityInfoForm  ctor of the class
 * @param parent

 */
EnvironmentEntityInfoForm::EnvironmentEntityInfoForm(QWidget *parent)
    : QWidget{parent}
    , ui{new Ui::EnvironmentEntityInfoForm}
    , ATTACHED_DIRECTIONS(gui_utils::vec_to_qstringlist(VFIConfigurationFileV3::get_valid_attached_directions()))
{
    ui->setupUi(this);
    pose_data_form_ = new PoseDataForm(this);
    ui->environmentEntityInfoFormLayout->insertRow(2, pose_data_form_);
    fill_fixed_comboboxes();
}

 /**
 * @brief EnvironmentEntityInfoForm::~EnvironmentEntityInfoForm destructor of the class
 */
EnvironmentEntityInfoForm::~EnvironmentEntityInfoForm()
{
    delete ui;
}

void EnvironmentEntityInfoForm::fill_fixed_comboboxes()
{
    gui_utils::set_combobox_items(ui->environment_entity_attached_direction_comboBox, ATTACHED_DIRECTIONS, {});
}

void EnvironmentEntityInfoForm::set_entity_data(const VFIConfigurationFile::ENVIRONMENT_ENTITY& environment_entity)
{   
    ui->environment_entity_name_lineEdit->setText(QString::fromStdString(environment_entity.name));
    pose_data_form_->set_pose_data(environment_entity.pose);
    ui->environment_entity_attached_direction_comboBox->setCurrentText(QString::fromStdString(environment_entity.attached_direction));
}

 VFIConfigurationFile::ENVIRONMENT_ENTITY EnvironmentEntityInfoForm::get_entity_data() const
{
    VFIConfigurationFile::ENVIRONMENT_ENTITY environment_entity;
    environment_entity.name = ui->environment_entity_name_lineEdit->text().toStdString();
    environment_entity.pose = pose_data_form_->get_pose_data();
    environment_entity.attached_direction = ui->environment_entity_attached_direction_comboBox->currentText().toStdString();
    return environment_entity;
}

void EnvironmentEntityInfoForm::set_editable(bool checked){
    ui->environment_entityInfoGroupBox->setEnabled(checked);
}

void EnvironmentEntityInfoForm::clear()
{
    ui->environment_entity_name_lineEdit->clear();
    pose_data_form_->clear();
    ui->environment_entity_attached_direction_comboBox->setCurrentIndex(0);
}











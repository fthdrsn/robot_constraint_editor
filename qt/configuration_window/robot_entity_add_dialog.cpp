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

#include "robot_entity_add_dialog.h"
#include "./ui_robot_entity_add_dialog.h"



/**
 * @brief AddRobotEntityDialog::AddRobotEntityDialog  ctor of the class
 * @param parent

 */
AddRobotEntityDialog::AddRobotEntityDialog(QWidget *parent)
    : QDialog{parent}
    , ui{new Ui::AddRobotEntityDialog}
{
    ui->setupUi(this);
    robot_entity_form_ = new RobotEntityInfoForm(this);
    ui->robotEntityAddDialogVerticalLayout->insertWidget(0, robot_entity_form_);
    initialize_entity_data();
}

 /**
 * @brief AddRobotEntityDialog::~AddRobotEntityDialog destructor of the class
 */
AddRobotEntityDialog::~AddRobotEntityDialog()
{
    delete ui;
    delete robot_entity_form_;
}

void AddRobotEntityDialog::initialize_entity_data()
{
    robot_entity_form_->clear();
}

void AddRobotEntityDialog::set_entity_data(const VFIConfigurationFile::ROBOT_ENTITY& robot_entity)
{   
    robot_entity_form_->set_entity_data(robot_entity);
}

 VFIConfigurationFile::ROBOT_ENTITY AddRobotEntityDialog::get_entity_data() const
{
    VFIConfigurationFile::ROBOT_ENTITY robot_entity= robot_entity_form_->get_entity_data();
    return robot_entity;
}












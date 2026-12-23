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

#include "environment_entity_add_dialog.h"
#include "./ui_environment_entity_add_dialog.h"



/**
 * @brief AddEnvironmentEntityDialog::AddEnvironmentEntityDialog  ctor of the class
 * @param parent

 */
AddEnvironmentEntityDialog::AddEnvironmentEntityDialog(QWidget *parent)
    : QDialog{parent}
    , ui{new Ui::AddEnvironmentEntityDialog}
{
    ui->setupUi(this);
    environment_entity_form_ = new EnvironmentEntityInfoForm(this);
    ui->environmentEntityAddDialogVerticalLayout->insertWidget(0, environment_entity_form_);
    initialize_entity_data();
}

 /**
 * @brief AddEnvironmentEntityDialog::~AddEnvironmentEntityDialog destructor of the class
 */
AddEnvironmentEntityDialog::~AddEnvironmentEntityDialog()
{
    delete ui;
    delete environment_entity_form_;
}

void AddEnvironmentEntityDialog::initialize_entity_data()
{
    environment_entity_form_->clear();
}

void AddEnvironmentEntityDialog::set_entity_data(const VFIConfigurationFile::ENVIRONMENT_ENTITY& environment_entity)
{   
    environment_entity_form_->set_entity_data(environment_entity);
}

 VFIConfigurationFile::ENVIRONMENT_ENTITY AddEnvironmentEntityDialog::get_entity_data() const
{
    VFIConfigurationFile::ENVIRONMENT_ENTITY environment_entity= environment_entity_form_->get_entity_data();
    return environment_entity;
}












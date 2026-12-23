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

#include "constraint_add_dialog.h"
#include "./ui_constraint_add_dialog.h"


/**
 * @brief ConstraintAddDialog::ConstraintAddDialog  ctor of the class
 * @param parent
 * @param rce

 */
AddConstraintDialog::AddConstraintDialog(RobotConstraintEditor& rce, QWidget *parent)
    : QDialog{parent}
    , ui{new Ui::AddConstraintDialog}
    , rce_(rce)
{
    ui->setupUi(this);
    constraint_info_form_ = new ConstraintInfoForm(rce_, this);
    ui->constraintAddDialogVerticalLayout->insertWidget(0, constraint_info_form_);
    initialize_constraint_data();
}

/**
 * @brief AddConstraintDialog::~AddConstraintDialog destructor of the class
 */
AddConstraintDialog::~AddConstraintDialog()
{
    delete ui;
}
/**
 * @brief AddConstraintDialog::set_constraint_data sets the data for the constraint
 * @param constraint the constraint data
 */
void AddConstraintDialog::set_constraint_data(const VFIConfigurationFile::DataV3& constraint)
{
    constraint_info_form_->set_constraint(constraint);
}

/**
 * @brief AddConstraintDialog::get_constraint_data gets the data for the constraint
 * @return the constraint data
 */
VFIConfigurationFile::DataV3 AddConstraintDialog::get_constraint_data() const
{
    return constraint_info_form_->get_constraint();
}

void AddConstraintDialog::initialize_constraint_data()
{
    constraint_info_form_->clear();
}



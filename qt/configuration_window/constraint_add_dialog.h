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
#   Robot Constraint Editor
#   Author: Juan Jose Quiroz Omana (email: juanjose.quirozomana@manchester.ac.uk)
#
#   Contributors:
#   Author:
#
# ################################################################
*/

#pragma once
#include <QWidget>
#include <QMessageBox>
#include <QComboBox>
#include "gui_utils.h"
#include <dqrobotics_extensions/robot_constraint_editor/robot_constraint_editor.hpp>
#include <dqrobotics/utils/DQ_Geometry.h>
#include "constraint_info_form.h"

QT_BEGIN_NAMESPACE
using namespace DQ_robotics_extensions;
using namespace DQ_robotics;
namespace Ui {
class AddConstraintDialog;
}
QT_END_NAMESPACE

class AddConstraintDialog : public QDialog
{
    Q_OBJECT

public:
    AddConstraintDialog(RobotConstraintEditor& rce, QWidget *parent = nullptr);
    ~AddConstraintDialog();

    void set_constraint_data(const VFIConfigurationFile::DataV3& constraint);
    VFIConfigurationFile::DataV3 get_constraint_data() const;
    
private:
    Ui::AddConstraintDialog *ui;
    RobotConstraintEditor& rce_;
    ConstraintInfoForm* constraint_info_form_;

    void initialize_constraint_data();
};


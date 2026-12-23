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
#include <QDialog>
#include <QMessageBox>
#include "gui_utils.h"
#include <dqrobotics_extensions/robot_constraint_editor/robot_constraint_editor.hpp>
#include "robot_entity_info_form.h"
QT_BEGIN_NAMESPACE
using namespace DQ_robotics_extensions;
namespace Ui {
class AddRobotEntityDialog;
}
QT_END_NAMESPACE

class AddRobotEntityDialog : public QDialog
{
    Q_OBJECT

public:
    AddRobotEntityDialog(QWidget *parent = nullptr);
    ~AddRobotEntityDialog();

    void set_entity_data(const VFIConfigurationFile::ROBOT_ENTITY& robot_entity);
    VFIConfigurationFile::ROBOT_ENTITY get_entity_data() const;
    void initialize_entity_data();
 
private:
    Ui::AddRobotEntityDialog *ui;
    RobotEntityInfoForm* robot_entity_form_;
};


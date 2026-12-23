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
#include "gui_utils.h"
#include <dqrobotics_extensions/robot_constraint_editor/robot_constraint_editor.hpp>
#include "pose_data_form.h"
QT_BEGIN_NAMESPACE
using namespace DQ_robotics_extensions;
namespace Ui {
class EnvironmentEntityInfoForm;
}
QT_END_NAMESPACE

class EnvironmentEntityInfoForm : public QWidget
{
    Q_OBJECT

public:
    EnvironmentEntityInfoForm(QWidget *parent = nullptr);
    ~EnvironmentEntityInfoForm();

    void set_entity_data(const VFIConfigurationFile::ENVIRONMENT_ENTITY& environment_entity);
    VFIConfigurationFile::ENVIRONMENT_ENTITY get_entity_data() const;
    void set_editable(bool checked);
    void clear();
 
private:
    Ui::EnvironmentEntityInfoForm *ui;
    PoseDataForm* pose_data_form_;
    const QStringList ATTACHED_DIRECTIONS;
    void fill_fixed_comboboxes();
};


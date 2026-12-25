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
QT_BEGIN_NAMESPACE
using namespace DQ_robotics_extensions;
namespace Ui {
class PoseDataForm;
}
QT_END_NAMESPACE

class PoseDataForm : public QWidget
{
    Q_OBJECT

public:
    PoseDataForm(QWidget *parent = nullptr);
    ~PoseDataForm();

    void set_pose_data(const VFIConfigurationFile::POSE& pose_data);
    VFIConfigurationFile::POSE get_pose_data() const;
    static VFIConfigurationFile::POSE get_default_pose_data();
    void clear();

private slots:
    void quaternion_radioButton_toggled(bool checked);
 
private:
    Ui::PoseDataForm *ui;
    void _connect_signal_to_slots();
};


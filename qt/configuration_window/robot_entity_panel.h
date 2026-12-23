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
#include "robot_entity_info_form.h"
#include "robot_entity_add_dialog.h"

QT_BEGIN_NAMESPACE
using namespace DQ_robotics_extensions;
namespace Ui {
class RobotEntityPanel;
}
QT_END_NAMESPACE

class RobotEntityPanel : public QWidget
{
    Q_OBJECT

public:
    RobotEntityPanel(RobotConstraintEditor& rce, QWidget *parent = nullptr);
    ~RobotEntityPanel();

private slots:
    void robot_entity_comboBox_changed(QString entity_name); //Triggered when user changes robot entity using respective comboBox
    void robot_entity_enable_toggled(bool checked); //Triggered when user toggles the enable checkbox for robot entity
    void robot_entity_replace_button_clicked(); //Triggered when user clicks the replace button for robot entity
    void robot_entity_delete_button_clicked(); //Triggered when user clicks the delete button for robot entity
    void robot_entity_add_button_clicked(); //Triggered when user clicks the add button for robot entity

public slots:
    void reload_data(); //Refreshes the config file and updates the GUI fields accordingly

signals:
    void document_changed();
    
private:
    Ui::RobotEntityPanel *ui;
    RobotConstraintEditor& rce_;
    RobotEntityInfoForm* robot_entity_info_form_;
   
    void _connect_signal_to_slots();
    void reload_data_inside(const QString& entity_name_to_reload);

};


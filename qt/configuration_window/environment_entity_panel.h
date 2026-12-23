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
#include "environment_entity_info_form.h"
#include "environment_entity_add_dialog.h"

QT_BEGIN_NAMESPACE
using namespace DQ_robotics_extensions;
namespace Ui {
class EnvironmentEntityPanel;
}
QT_END_NAMESPACE

class EnvironmentEntityPanel : public QWidget
{
    Q_OBJECT

public:
    EnvironmentEntityPanel(RobotConstraintEditor& rce, QWidget *parent = nullptr);
    ~EnvironmentEntityPanel();

private slots:
    void environment_entity_comboBox_changed(QString entity_name); //Triggered when user changes environment entity using respective comboBox
    void environment_entity_enable_toggled(bool checked); //Triggered when user toggles the enable checkbox for environment entity
    void environment_entity_replace_button_clicked(); //Triggered when user clicks the replace button for environment entity
    void environment_entity_delete_button_clicked(); //Triggered when user clicks the delete button for environment entity
    void environment_entity_add_button_clicked(); //Triggered when user clicks the add button for environment entity
public slots:
    void reload_data(); //Refreshes the config file and updates the GUI fields accordingly

signals:
    void document_changed();
    
private:
    Ui::EnvironmentEntityPanel *ui;
    RobotConstraintEditor& rce_;
    EnvironmentEntityInfoForm* environment_entity_info_form_;

    void _connect_signal_to_slots();
    void reload_data_inside(const QString& entity_name_to_reload);

};


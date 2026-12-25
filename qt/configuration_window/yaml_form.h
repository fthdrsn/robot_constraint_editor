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
#include <dqrobotics_extensions/robot_constraint_editor/vfi_configuration_file_yaml.hpp>
QT_BEGIN_NAMESPACE
using namespace DQ_robotics_extensions;
namespace Ui {
class YamlTextForm;
}
QT_END_NAMESPACE

class YamlTextForm: public QWidget
{
    Q_OBJECT

public:
    YamlTextForm(RobotConstraintEditor& rce, QWidget *parent = nullptr);
    ~YamlTextForm();

private slots:
    void apply_yaml_button_clicked();


public slots:
    void reload_data(); //Refreshes the config file and updates the GUI fields accordingly
    void yaml_enable_toggled(bool checked); //Triggered when user toggles the enable checkbox for robot entity

signals:
    void document_changed();
    
private:
    Ui::YamlTextForm *ui;
    RobotConstraintEditor& rce_;
   

    void fill_yaml_text_form(); //Fills the yaml text form with the current data of the config file
    void _connect_signal_to_slots();

};


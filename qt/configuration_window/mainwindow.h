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
#include <QMainWindow>
#include <QFile>
#include <dqrobotics_extensions/robot_constraint_editor/robot_constraint_editor.hpp>
#include <dqrobotics_extensions/robot_constraint_editor/vfi_configuration_file_yaml.hpp>
#include <dqrobotics_extensions/robot_constraint_editor/vfi_configuration_file_v3.hpp>
#include "open_constraint_file_dialog.h"
#include <QPointer>
#include <iostream>
#include <QMessageBox>
#include <dqrobotics/utils/DQ_Geometry.h>

QT_BEGIN_NAMESPACE
using namespace DQ_robotics_extensions;
using namespace DQ_robotics;
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void file_open_value_returned_from_dialog(QString file_path);
private slots:
    void open_file_action_triggered();
    void robot_entity_comboBox_changed(QString entity_name); //Triggered when user changes robot entity using respective comboBox
    void environment_entity_comboBox_changed(QString entity_name); //Triggered when user changes environment entity using respective comboBox
    void constraint_comboBox_changed(QString constraint_tag); //Triggered when user changes constraint tage using respective comboBox
    void vfi_type_comboBox_changed(QString vfi_type); //Triggered when user changes vfi type using respective comboBox
    void constraint_first_primitive_type_comboBox_changed(QString primitive_type); //Triggered when user changes constraint primitive type using respective comboBox
    void constraint_second_primitive_type_comboBox_changed(QString primitive_type); //Triggered when user changes constraint primitive type using respective comboBox

    void robot_entity_enable_toggled(bool checked); //Triggered when user toggles the enable checkbox for robot entity
    void environment_entity_enable_toggled(bool checked); //Triggered when user toggles the enable checkbox for environment entity
    void constraint_enable_toggled(bool checked); //Triggered when user toggles the enable checkbox for constraint

    void robot_entity_replace_button_clicked(); //Triggered when user clicks the replace button for robot entity
    void robot_entity_delete_button_clicked(); //Triggered when user clicks the delete button for robot entity
    void environment_entity_replace_button_clicked(); //Triggered when user clicks the replace button for environment entity
    void environment_entity_delete_button_clicked(); //Triggered when user clicks the delete button for environment entity
    void constraint_replace_button_clicked(); //Triggered when user clicks the replace button for constraint
    void constraint_delete_button_clicked(); //Triggered when user clicks the delete button for constraint
    
private:
    Ui::MainWindow *ui;
    QString constraint_file_filepath_;
    std::shared_ptr<VFIConfigurationFileYaml> vfi_yaml_;
    RobotConstraintEditor rce_;
    VFIConfigurationFile::DOCUMENT_V3 config_document_; //Store the document object here to avoid reloading the file multiple times
    QStringList robot_entity_names_;
    QStringList environment_entity_names_;
    QStringList constraint_tags_;

    const QStringList PRIMITIVE_TYPES;
    const QStringList DIRECTIONS;
    const QStringList ATTACHED_DIRECTIONS;
    const QStringList VFI_TYPES;

    void _connect_signal_to_slots(); //Connects the signals to their corresponding slots.
    void fill_comboboxes(); //Fills the comboboxes with the robot entities, environment entities and constraints from the loaded document.
    void refresh_config_file(); //Refreshes data whenever a change is saved by user in the GUI.

    QStringList find_entities_on_line(const VFIConfigurationFile::ROBOT_ENTITY& entity_line);
    QStringList find_entities_on_line(const VFIConfigurationFile::ENVIRONMENT_ENTITY& entity_line);

};


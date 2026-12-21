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

QT_BEGIN_NAMESPACE
using namespace DQ_robotics_extensions;
using namespace DQ_robotics;
namespace Ui {
class ConstraintPanel;
}
QT_END_NAMESPACE

class ConstraintPanel : public QWidget
{
    Q_OBJECT

public:
    ConstraintPanel(RobotConstraintEditor& rce, QWidget *parent = nullptr);
    ~ConstraintPanel();

private slots:
    void constraint_comboBox_changed(QString entity_name); //Triggered when user changes constraint tag using respective comboBox
    void constraint_enable_toggled(bool checked); //Triggered when user toggles the enable checkbox for constraint
    void constraint_replace_button_clicked(); //Triggered when user clicks the replace button for constraint
    void constraint_delete_button_clicked(); //Triggered when user clicks the delete button for constraint
    
    void vfi_type_comboBox_changed(QString vfi_type); //Triggered when user changes vfi type using respective comboBox
    void constraint_first_primitive_type_comboBox_changed(QString primitive_type); //Triggered when user changes constraint primitive type using respective comboBox
    void constraint_second_primitive_type_comboBox_changed(QString primitive_type); //Triggered when user changes constraint primitive type using respective comboBox
    void constraint_first_entity_comboBox_changed(QString entity_name); //Triggered when user changes first entity using respective comboBox
    void constraint_second_entity_comboBox_changed(QString entity_name); //Triggered when user changes second entity using respective comboBox

public slots:
    void reload_data(); //Refreshes the config file and updates the GUI fields accordingly

signals:
    void document_changed();
    
private:
    Ui::ConstraintPanel *ui;
    RobotConstraintEditor& rce_;

    const QStringList PRIMITIVE_TYPES;
    const QStringList DIRECTIONS;
    const QStringList VFI_TYPES;

    struct EntityDataWidgets {
    QComboBox* main_entity;         // comboBox for selecting main entity 
    QComboBox* primitive_type;       // constraint_first/second primitive type comboBox
    QComboBox* point1;       // constraint_first/second_entity_comboBox_2
    QComboBox* point2;       // constraint_first/second_entity_comboBox_3
    QWidget*   point_rows;   // constraint_first/second_entityQWidget (shown/hidden)
    QLabel*    point_label;  // constraint_first/second_entity_label (shown/hidden)
    };

    EntityDataWidgets first_entity_widgets_;
    EntityDataWidgets second_entity_widgets_;
  
    void _connect_signal_to_slots();
    void fill_fixed_comboboxes();

    QStringList find_entities_on_line(const VFIConfigurationFile::ROBOT_ENTITY& entity_line);
    QStringList find_entities_on_line(const VFIConfigurationFile::ENVIRONMENT_ENTITY& entity_line);
    void init_constraint_panel();
    void fill_common_constraint_fields(const VFIConfigurationFile::DataV3& vfis);
    void fill_entity(const VFIConfigurationFile::ENVIRONMENT_TO_ROBOT_DATA_V3& v);
    void fill_entity(const VFIConfigurationFile::ROBOT_TO_ROBOT_DATA_V3& v);
    void fill_linesegment_extra_entities(const EntityDataWidgets& entity_widgets, const QStringList& entities_on_line, const QString& point1, const QString& point2);
    std::vector<std::string> get_entity_names_by_primitive_type(const EntityDataWidgets& entity_widgets);
    void reload_data_inside(const QString& constraint_tag_to_reload);
};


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
#include "constraint_add_dialog.h"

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
    void constraint_add_button_clicked(); //Triggered when user clicks the add button for constraint
    
public slots:
    void reload_data(); //Refreshes the config file and updates the GUI fields accordingly

signals:
    void document_changed();
    
private:
    Ui::ConstraintPanel *ui;
    RobotConstraintEditor& rce_;
    ConstraintInfoForm* constraint_info_form_;

    void _connect_signal_to_slots();
    void init_constraint_panel();
    void reload_data_inside(const QString& constraint_tag_to_reload);
};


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
#   Minimal Example
#   Author: Juan Jose Quiroz Omana (email: juanjose.quirozomana@manchester.ac.uk)
#
#   Contributors:
#   Author:
#
# ################################################################
*/

#include "mainwindow.h"
#include "./ui_mainwindow.h"

/**
 * @brief MainWindow::MainWindow  ctor of the class
 * @param parent
 */

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow{parent}
    , ui{new Ui::MainWindow}
    , vfi_yaml_(std::make_shared<DQ_robotics_extensions::VFIConfigurationFileYaml>())
    , rce_(vfi_yaml_)
{
    ui->setupUi(this);
    robot_entity_panel_ = new RobotEntityPanel(rce_,this);
    environment_entity_panel_ = new EnvironmentEntityPanel(rce_,this);
    constraint_panel_ = new ConstraintPanel(rce_,this);
    yaml_form_ = new YamlTextForm(rce_,this);

    ui->entitiesVerticalLayout->insertWidget(0, robot_entity_panel_); //Add the robot entity panel to the main window
    ui->entitiesVerticalLayout->insertWidget(1, environment_entity_panel_); //Add
   
    ui->vfiGroupPanelGridLayout->replaceWidget(ui->constaint_QWidget, constraint_panel_); //Remove the constraint panel from the main window
    ui->main_splitter->insertWidget(1, yaml_form_);

    ui->vfi_group_panel_GroupBox->setVisible(false);
    yaml_form_->setVisible(false);
    _connect_signal_to_slots();
}

/**
 * @brief MainWindow::~MainWindow destructor of the class
 */
MainWindow::~MainWindow()
{
    delete ui;
}

/**
 * @brief MainWindow::_connect_signal_to_slots connects the signals to their
 *                                             corresponding slots. This method must be called in the ctor
 *                                             of the class.https://doc.qt.io/qt-6/signalsandslots.html
 */
void MainWindow::_connect_signal_to_slots()
{
    QObject::connect(ui->open_file_action, &QAction::triggered, this, &MainWindow::open_file_action_triggered);
    QObject::connect(robot_entity_panel_, &RobotEntityPanel::document_changed, constraint_panel_, &ConstraintPanel::reload_data);
    QObject::connect(environment_entity_panel_, &EnvironmentEntityPanel::document_changed, constraint_panel_, &ConstraintPanel::reload_data);
    QObject::connect(ui->yaml_toggle_QPushButton, &QPushButton::clicked, this, &MainWindow::yaml_toggle_pushButton_clicked);
    
    // Connect the document_changed signal from the panels to the reload_data in yaml text form
    QObject::connect(robot_entity_panel_, &RobotEntityPanel::document_changed, yaml_form_, &YamlTextForm::reload_data);
    QObject::connect(environment_entity_panel_, &EnvironmentEntityPanel::document_changed, yaml_form_, &YamlTextForm::reload_data);
    QObject::connect(constraint_panel_, &ConstraintPanel::document_changed, yaml_form_, &YamlTextForm::reload_data);
    
    // Connect the document_changed signal from the yaml_form_ to the reload_data slots of panels
    QObject::connect(yaml_form_, &YamlTextForm::document_changed, robot_entity_panel_, &RobotEntityPanel::reload_data);
    QObject::connect(yaml_form_, &YamlTextForm::document_changed, environment_entity_panel_, &EnvironmentEntityPanel::reload_data);
    QObject::connect(yaml_form_, &YamlTextForm::document_changed, constraint_panel_, &ConstraintPanel::reload_data);

}


/**
 * @brief MainWindow::file_open_value_returned_from_dialog Is a QT slot which accepts the file path to a valid VFI config file.
 *                                                          It stores this value in the constraint_file_filepath_ member variable.
 *                                                          This is value is also saved to the text field of text label in the the main window.
 *                                                          The value is shortened if over a certain length for visual simplicity.
 *                                                          It is connected not in open_file_action_triggered
 * @param file_path
 */
void MainWindow::file_open_value_returned_from_dialog(QString file_path)
{   this->constraint_file_filepath_ = file_path;
    std::cout << "File path returned from dialog: " << file_path.toStdString() << std::endl;
    if (file_path.length()>60){
        MainWindow::ui->constraint_file_label->setText("File: ..."+file_path.right(60)); // prevents file path wrap arround at default size
    }
    else{
        MainWindow::ui->constraint_file_label->setText("File: "+file_path);
    }
    rce_.load_data(constraint_file_filepath_.toStdString());
    robot_entity_panel_->reload_data(); //Refreshes the robot entity panel with the data from the newly loaded file
    environment_entity_panel_->reload_data(); //Refreshes the environment entity panel with the data from the newly loaded file
    constraint_panel_->reload_data(); //Refreshes the constraint panel with the data from the newly loaded file
    yaml_form_->reload_data(); //Refreshes the yaml text form with the data from the newly loaded file
    ui->vfi_group_panel_GroupBox->setVisible(true);
    yaml_form_->setVisible(true);
}

/**
 * @brief MainWindow::open_file_action_triggered is a QT slot which responds to the action of the user opening a new file
 *                                               (either by pressing the hotbar button or by using the shortcut Ctrl+o .
 *                                               It disables the main window, connects the signals and slots needed to return a value                                                 and simply waits for the value to be returned.
 */
void MainWindow::open_file_action_triggered()
{
    setEnabled(0); // disabled to prevent additional dialogs being opened
    OpenConstraintFileDialog open_file_dialog;
    //following connection not opened in constructor as does not need to be open for lifetime of program
    QObject::connect(&open_file_dialog,&OpenConstraintFileDialog::return_open_file_to_window,this,&MainWindow::file_open_value_returned_from_dialog);
    open_file_dialog.show();
    if (!open_file_dialog.exec())
    {
        setEnabled(1);
    }
}

void MainWindow::yaml_toggle_pushButton_clicked()
{
    //Triggered when user clicks the toggle YAML button
    if (yaml_form_->isVisible())
    {
        yaml_form_->setVisible(false);
    }
    else
    {
        yaml_form_->setVisible(true);
    }
}



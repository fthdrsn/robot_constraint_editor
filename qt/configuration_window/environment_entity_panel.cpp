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

#include "environment_entity_panel.h"
#include "./ui_environment_entity_panel.h"



/**
 * @brief EnvironmentEntityPanel::EnvironmentEntityPanel  ctor of the class
 * @param parent
 * @param rce

 */
EnvironmentEntityPanel::EnvironmentEntityPanel(RobotConstraintEditor& rce, QWidget *parent)
    : QWidget{parent}
    , ui{new Ui::EnvironmentEntityPanel}
    , rce_(rce)
{
    ui->setupUi(this);
    environment_entity_info_form_ = new EnvironmentEntityInfoForm(this);
    ui->environmentEntityVerticalLayout->insertWidget(2, environment_entity_info_form_);
    ui->environment_entity_enable_checkBox->setVisible(false);
    environment_entity_enable_toggled(false);
 
    _connect_signal_to_slots();
}

/**
 * @brief EnvironmentEntityPanel::~EnvironmentEntityPanel destructor of the class
 */
EnvironmentEntityPanel::~EnvironmentEntityPanel()
{
    delete ui;
    delete environment_entity_info_form_;
}

/**
 * @brief EnvironmentEntityPanel::_connect_signal_to_slots connects the signals to their
 *                                             corresponding slots. This method must be called in the ctor
 *                                             of the class.https://doc.qt.io/qt-6/signalsandslots.html
 */
void EnvironmentEntityPanel::_connect_signal_to_slots()
{
    
    QObject::connect(ui->environment_entity_comboBox, &QComboBox::currentTextChanged, this, &EnvironmentEntityPanel::environment_entity_comboBox_changed);
    QObject::connect(ui->environment_entity_enable_checkBox, &QCheckBox::toggled, this, &EnvironmentEntityPanel::environment_entity_enable_toggled);
    QObject::connect(ui->environment_entity_replaceQPushButton, &QPushButton::clicked, this, &EnvironmentEntityPanel::environment_entity_replace_button_clicked);
    QObject::connect(ui->environment_entity_deleteQPushButton, &QPushButton::clicked, this, &EnvironmentEntityPanel::environment_entity_delete_button_clicked);
    QObject::connect(ui->environment_entity_addQPushButton, &QPushButton::clicked, this, &EnvironmentEntityPanel::environment_entity_add_button_clicked);
}

void EnvironmentEntityPanel::environment_entity_comboBox_changed(QString entity_name)
{   //User selected a environment entity from the comboobx
    if (entity_name == "Select an environment entity") {
        environment_entity_info_form_->setVisible(false);
        ui->environment_entity_enable_checkBox->setVisible(false);
        ui->environment_entity_enable_checkBox->setChecked(false);
        return;
    }
    const VFIConfigurationFile::ENVIRONMENT_ENTITY* environment_entity = rce_.find_environment_entity(entity_name.toStdString());
    if (!environment_entity) {
        environment_entity_info_form_->setVisible(false);
        ui->environment_entity_enable_checkBox->setVisible(false);
        ui->environment_entity_enable_checkBox->setChecked(false);
        return;
    }
    environment_entity_info_form_->setVisible(true);
    ui->environment_entity_enable_checkBox->setVisible(true);
    environment_entity_info_form_->set_entity_data(*environment_entity);
}

void EnvironmentEntityPanel::environment_entity_enable_toggled(bool checked)
{
    environment_entity_info_form_->set_editable(checked);
    ui->environment_entity_replace_deleteQwidget->setVisible(checked);
}

void EnvironmentEntityPanel::environment_entity_replace_button_clicked()
{
    //Triggered when user clicks the replace button for environment entity
    QString entity_name = ui->environment_entity_comboBox->currentText();

    //Create a new environment entity object and fill it with the data from the GUI fields
    VFIConfigurationFile::ENVIRONMENT_ENTITY environment_entity= environment_entity_info_form_->get_entity_data();
  
    // Use the rce_ to update the robot entity in the document
    const auto backup = rce_.get_document();   // a copy of the current state                      // check the result
    try{
    rce_.replace_environment_entity(entity_name.toStdString(), environment_entity);
    rce_.validate();                       // check the result
    }
    catch(const std::exception& e){
       QMessageBox::critical(
            this,
            "Configuration Error",
            QString::fromStdString(e.what())
        );
        rce_.set_document(backup);            
        reload_data_inside(entity_name); //Refreshes the robot entity panel with the data from the newly loaded file
        return;
    }
    reload_data_inside(QString::fromStdString(environment_entity.name)); //Refreshes the robot entity panel with the data from the newly loaded file
    emit document_changed(); //Emit signal to notify that the document has changed
}

void EnvironmentEntityPanel::environment_entity_delete_button_clicked()
{
        //Triggered when user clicks the delete button for environment entity. Note that if the environment entity is used in any constraint, 
        //it will not be deleted and an error message will be shown to the user.
        QString environment_entity_name = ui->environment_entity_comboBox->currentText();
        QMessageBox::StandardButton reply = QMessageBox::question(
            this,
            "Delete Environment Entity",
            "Are you sure you want to delete the environment entity '" + environment_entity_name + "'?",
            QMessageBox::Yes | QMessageBox::No
        );
        if (reply == QMessageBox::Yes) {
        //Triggered when user clicks the delete button for environment entity. Note that if the environment entity is used in any constraint, 
        //it will not be deleted and an error message will be shown to the user.
        try{
            rce_.remove_entity(environment_entity_name.toStdString());
        }
        catch(const std::exception& e){
            QMessageBox::critical(
                this,
                "Configuration Error",
                QString::fromStdString(e.what())
            );

            return;
        }   
            reload_data_inside(QString("Select an environment entity")); //Refreshes the environment entity panel with the data from the newly loaded file
            emit document_changed(); //Emit signal to notify that the document has changed
        }
}




void EnvironmentEntityPanel::reload_data_inside(const QString& entity_name_to_reload)
{   

    QStringList entity_names= {"Select an environment entity"};
    entity_names.append(gui_utils::vec_to_qstringlist(rce_.get_environment_entity_names()));
    gui_utils::set_combobox_items(ui->environment_entity_comboBox, entity_names, entity_name_to_reload);
    environment_entity_comboBox_changed(ui->environment_entity_comboBox->currentText());

}
void EnvironmentEntityPanel::reload_data()
{   
    reload_data_inside(ui->environment_entity_comboBox->currentText());
}

void EnvironmentEntityPanel::environment_entity_add_button_clicked(){
    const auto backup = rce_.get_document();   // a copy of the current state
    AddEnvironmentEntityDialog dialog(this);
    while (dialog.exec() == QDialog::Accepted) {
        try {
            const auto new_entity = dialog.get_entity_data();
            rce_.add_environment_entity(new_entity);
            rce_.validate();                       // check the result
            reload_data_inside(QString::fromStdString(new_entity.name));
            emit document_changed();
            return;                
        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Configuration Error", QString::fromStdString(e.what()));
            rce_.set_document(backup);             // undo: put the old document back
            
        }
    }

}






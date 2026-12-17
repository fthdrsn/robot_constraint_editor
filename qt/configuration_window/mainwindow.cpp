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


namespace {

     QStringList vec_to_qstringlist(const std::vector<std::string>& vec)
    {
        QStringList qlist;
        for (const auto& str : vec)
            qlist.append(QString::fromStdString(str));
        return qlist;
    }

    
    const double EPS = 1e-6; //Epsilon value for floating point comparisons
     
    DQ str_to_dq_directions(const std::string& direction_str)
    {
    const std::map<std::string, DQ> directions = {
    {"i_", i_}, {"-i_", -1*i_},
    {"j_", j_}, {"-j_", -1*j_},
    {"k_", k_}, {"-k_", -1*k_}
    };
    auto it = directions.find(direction_str);
    if (it != directions.end()) {
        return it->second;
    }
    throw std::invalid_argument("Invalid direction string: " + direction_str);
    }
   
    bool is_point_on_line(const VFIConfigurationFile::POSE& line_pose, const std::string& attached_direction,
                   const VFIConfigurationFile::POSE& point_pose)
    {
        DQ line_local_direction = str_to_dq_directions(attached_direction);  
        DQ line_orientation=normalize(DQ(line_pose.rotation[0], line_pose.rotation[1], line_pose.rotation[2], line_pose.rotation[3]));  
        DQ line_translation=DQ(0.0, line_pose.translation[0], line_pose.translation[1], line_pose.translation[2]);
        DQ line_global_direction = line_orientation * line_local_direction * line_orientation.conj();
        DQ pluck_line=line_global_direction+E_*(cross(line_translation,line_global_direction));
        DQ point=DQ(0.0, point_pose.translation[0], point_pose.translation[1], point_pose.translation[2]);
        double distance_squared = DQ_Geometry::point_to_line_squared_distance(point, pluck_line);
        return distance_squared <= EPS*EPS; // Check if the distance is within the tolerance
    }


}
/**
 * @brief MainWindow::MainWindow  ctor of the class
 * @param parent
 */

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow{parent}
    , ui{new Ui::MainWindow}
    , vfi_yaml_(std::make_shared<DQ_robotics_extensions::VFIConfigurationFileYaml>())
    , rce_(vfi_yaml_)
    , PRIMITIVE_TYPES(vec_to_qstringlist(VFIConfigurationFileV3::get_valid_primitive_types()))
    , DIRECTIONS(vec_to_qstringlist(VFIConfigurationFileV3::get_valid_directions()))
    , ATTACHED_DIRECTIONS(vec_to_qstringlist(VFIConfigurationFileV3::get_valid_attached_directions()))
    , VFI_TYPES(vec_to_qstringlist(VFIConfigurationFileV3::get_valid_vfi_types()))
{
    ui->setupUi(this);
    //Do not show the VFI group panel until a valid file is loaded
    ui->vfi_group_panel_GroupBox->setVisible(false);
    ui->robot_entity_enable_checkBox->setVisible(false);
    ui->robot_entity_enable_checkBox->setChecked(false);
    ui->environment_entity_enable_checkBox->setVisible(false);
    ui->environment_entity_enable_checkBox->setChecked(false);
    ui->constraint_enable_checkBox->setVisible(false);
    //Disable the content of the robot entity, environment entity and constraint group boxes until the user enables them
    robot_entity_enable_toggled(false);
    environment_entity_enable_toggled(false);
    constraint_enable_toggled(false);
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
    QObject::connect(ui->robot_entity_comboBox, &QComboBox::currentTextChanged, this, &MainWindow::robot_entity_comboBox_changed);
    QObject::connect(ui->environment_entity_comboBox, &QComboBox::currentTextChanged, this, &MainWindow::environment_entity_comboBox_changed);
    QObject::connect(ui->constraint_comboBox, &QComboBox::currentTextChanged, this, &MainWindow::constraint_comboBox_changed);
    QObject::connect(ui->constraint_vfi_type_comboBox, &QComboBox::currentTextChanged, this, &MainWindow::vfi_type_comboBox_changed);
    QObject::connect(ui->constraint_first_primitive_type_comboBox, &QComboBox::currentTextChanged, this, &MainWindow::constraint_first_primitive_type_comboBox_changed);
    QObject::connect(ui->constraint_second_primitive_type_comboBox, &QComboBox::currentTextChanged, this, &MainWindow::constraint_second_primitive_type_comboBox_changed);

    QObject::connect(ui->robot_entity_enable_checkBox, &QCheckBox::toggled, this, &MainWindow::robot_entity_enable_toggled);
    QObject::connect(ui->environment_entity_enable_checkBox, &QCheckBox::toggled, this, &MainWindow::environment_entity_enable_toggled);
    QObject::connect(ui->constraint_enable_checkBox, &QCheckBox::toggled, this, &MainWindow::constraint_enable_toggled);

    QObject::connect(ui->robot_entity_replaceQPushButton, &QPushButton::clicked, this, &MainWindow::robot_entity_replace_button_clicked);
    QObject::connect(ui->environment_entity_replaceQPushButton, &QPushButton::clicked, this, &MainWindow::environment_entity_replace_button_clicked);
    QObject::connect(ui->constraint_replaceQPushButton, &QPushButton::clicked, this, &MainWindow::constraint_replace_button_clicked);
    
    QObject::connect(ui->robot_entity_deleteQPushButton, &QPushButton::clicked, this, &MainWindow::robot_entity_delete_button_clicked);
    QObject::connect(ui->environment_entity_deleteQPushButton, &QPushButton::clicked, this, &MainWindow::environment_entity_delete_button_clicked);
    QObject::connect(ui->constraint_deleteQPushButton, &QPushButton::clicked, this, &MainWindow::constraint_delete_button_clicked);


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
    //refresh_config_file();
    config_document_ = rce_.get_document();
    robot_entity_names_ = vec_to_qstringlist(rce_.get_robot_entity_names()); //Get the robot entity names as QStringList
    environment_entity_names_ = vec_to_qstringlist(rce_.get_environment_entity_names()); //Get the environment entity names as QStringList
    constraint_tags_ = vec_to_qstringlist(rce_.get_constraint_tags()); //Get the constraint tags as QStringList
    fill_comboboxes(); //Fills the comboboxes with the robot entities, environment entities and constraints from the loaded document.
    ui->vfi_group_panel_GroupBox->setVisible(true);
}

void MainWindow::fill_comboboxes()
{
    //Fill combobox for the robot entities
    ui->robot_entity_comboBox->clear();

    ui->robot_entity_comboBox->addItem("Select a robot entity");
    ui->robot_entity_comboBox->addItems(robot_entity_names_);
    
    ui->robot_entity_attached_direction_comboBox->clear();
    ui->robot_entity_attached_direction_comboBox->addItems(ATTACHED_DIRECTIONS);
    
    //Fill combobox for the environment entities
    ui->environment_entity_comboBox->clear();
    ui->environment_entity_comboBox->addItem("Select an environment entity");
    ui->environment_entity_comboBox->addItems(environment_entity_names_);

    ui->environment_entity_attached_direction_comboBox->clear();
    ui->environment_entity_attached_direction_comboBox->addItems(ATTACHED_DIRECTIONS);
    
    //Fill combobox for the constraints
    ui->constraint_comboBox->clear();
    ui->constraint_comboBox->addItem("Select a constraint");
    ui->constraint_comboBox->addItems(constraint_tags_);


    //Fill combobox for the VFI types
    ui->constraint_vfi_type_comboBox->clear();
    ui->constraint_vfi_type_comboBox->addItems(VFI_TYPES);

    //Fill combobox for the directions
    ui->constraint_direction_comboBox->clear();
    ui->constraint_direction_comboBox->addItems(DIRECTIONS);
  
    //Fill combobox for the primitive types
    ui->constraint_first_primitive_type_comboBox->clear();
    ui->constraint_first_primitive_type_comboBox->addItems(PRIMITIVE_TYPES);
    

    ui->constraint_second_primitive_type_comboBox->clear();
    ui->constraint_second_primitive_type_comboBox->addItems(PRIMITIVE_TYPES);
}

void MainWindow::robot_entity_comboBox_changed(QString entity_name)
{   //User selected a robot entity from the comboobx
    if (entity_name == "Select a robot entity") {
        ui->robot_entityInfoGroupBox->setVisible(false);
        ui->robot_entity_enable_checkBox->setVisible(false);
        ui->robot_entity_enable_checkBox->setChecked(false);
        return;
    }
    const VFIConfigurationFile::ROBOT_ENTITY* robot_entity = rce_.find_robot_entity(entity_name.toStdString());
    if (!robot_entity) {
        ui->robot_entityInfoGroupBox->setVisible(false);
        ui->robot_entity_enable_checkBox->setVisible(false);
        ui->robot_entity_enable_checkBox->setChecked(false);
        return;
    }
    ui->robot_entityInfoGroupBox->setVisible(true);
    ui->robot_entity_enable_checkBox->setVisible(true);
    ui->robot_entity_name_lineEdit->setText(QString::fromStdString(robot_entity->name));
    ui->robot_entity_robot_index_spinBox->setValue(robot_entity->robot_index);
    ui->robot_entity_joint_index_spinBox->setValue(robot_entity->joint_index);
    ui->robot_entity_translation_x_doubleSpinBox->setValue(robot_entity->offset.translation[0]);
    ui->robot_entity_translation_y_doubleSpinBox->setValue(robot_entity->offset.translation[1]);
    ui->robot_entity_translation_z_doubleSpinBox->setValue(robot_entity->offset.translation[2]);
    ui->robot_entity_rotation_w_doubleSpinBox->setValue(robot_entity->offset.rotation[0]);
    ui->robot_entity_rotation_x_doubleSpinBox->setValue(robot_entity->offset.rotation[1]);
    ui->robot_entity_rotation_y_doubleSpinBox->setValue(robot_entity->offset.rotation[2]);
    ui->robot_entity_rotation_z_doubleSpinBox->setValue(robot_entity->offset.rotation[3]);
    ui->robot_entity_attached_direction_comboBox->setCurrentText(QString::fromStdString(robot_entity->attached_direction));
}

void MainWindow::environment_entity_comboBox_changed(QString entity_name)
{
    if (entity_name == "Select an environment entity") {
        ui->environment_entityInfoGroupBox->setVisible(false);
        ui->environment_entity_enable_checkBox->setVisible(false);
        ui->environment_entity_enable_checkBox->setChecked(false);
        return;
    }
    const VFIConfigurationFile::ENVIRONMENT_ENTITY* environment_entity = rce_.find_environment_entity(entity_name.toStdString());
    if (!environment_entity) {
        ui->environment_entityInfoGroupBox->setVisible(false);
        ui->environment_entity_enable_checkBox->setVisible(false);
        ui->environment_entity_enable_checkBox->setChecked(false);
        return;
    }
    ui->environment_entityInfoGroupBox->setVisible(true);
    ui->environment_entity_enable_checkBox->setVisible(true);
    ui->environment_entity_name_lineEdit->setText(QString::fromStdString(environment_entity->name));
    ui->environment_entity_translation_x_doubleSpinBox->setValue(environment_entity->pose.translation[0]);
    ui->environment_entity_translation_y_doubleSpinBox->setValue(environment_entity->pose.translation[1]);
    ui->environment_entity_translation_z_doubleSpinBox->setValue(environment_entity->pose.translation[2]);
    ui->environment_entity_rotation_w_doubleSpinBox->setValue(environment_entity->pose.rotation[0]);
    ui->environment_entity_rotation_x_doubleSpinBox->setValue(environment_entity->pose.rotation[1]);
    ui->environment_entity_rotation_y_doubleSpinBox->setValue(environment_entity->pose.rotation[2]);
    ui->environment_entity_rotation_z_doubleSpinBox->setValue(environment_entity->pose.rotation[3]);
    ui->environment_entity_attached_direction_comboBox->setCurrentText(QString::fromStdString(environment_entity->attached_direction));
      
}

void MainWindow::constraint_comboBox_changed(QString constraint_tag)
{   
    if (constraint_tag == "Select a constraint") {
            ui->constraint_info_GroupBox->setVisible(false);
            ui->constraint_enable_checkBox->setVisible(false);
            ui->constraint_enable_checkBox->setChecked(false);
            return;
    }

    const auto* vfi_ptr = rce_.find_constraint(constraint_tag.toStdString()); //Find the constraint in the document and fill the GUI fields with its data
    if (!vfi_ptr) 
    {   
        std::cerr << "Constraint with tag '" << constraint_tag.toStdString() << "' not found." << std::endl;
        ui->constraint_info_GroupBox->setVisible(false);
        ui->constraint_enable_checkBox->setVisible(false);
        ui->constraint_enable_checkBox->setChecked(false);
        return; // If the constraint is not found, exit the function
       
    }
    ui->constraint_info_GroupBox->setVisible(true);
    ui->constraint_enable_checkBox->setVisible(true);
    std::visit([&](const auto& arg) {
                ui->constraint_tag_lineEdit->setText(QString::fromStdString(arg.tag));
                ui->constraint_vfi_type_comboBox->setCurrentText(QString::fromStdString(arg.vfi_type));
                ui->constraint_gain_doubleSpinBox->setValue(arg.vfi_gain);
                ui->constraint_safe_distance_doubleSpinBox->setValue(arg.safe_distance);
                ui->constraint_buffer_doubleSpinBox->setValue(arg.buffer);
                ui->constraint_direction_comboBox->setCurrentText(QString::fromStdString(arg.direction));
        }, *vfi_ptr);
        
        //All entities except for LINESEGMENT have only one entity, constraint_first_entity_comboBox and constraint_second_entity_comboBox 
        //are cleared and filled with the entity names from the document.
        ui->constraint_first_entity_comboBox->clear();
        ui->constraint_second_entity_comboBox->clear();

        //Following comboboxes are only used if the constraint primitive type is LINESEGMENT, otherwise they are cleared and left empty.
        ui->constraint_first_entity_comboBox_2->clear();
        ui->constraint_second_entity_comboBox_2->clear();
        ui->constraint_first_entity_comboBox_3->clear();
        ui->constraint_second_entity_comboBox_3->clear();

        //Next, check which variant type the vfi is and fill the corresponding fields in the GUI.
        if (const auto* v=std::get_if<VFIConfigurationFile::ENVIRONMENT_TO_ROBOT_DATA_V3>(vfi_ptr))
        {   
            //If it is ENVIRONMENT_TO_ROBOT_DATA, first entity is environment and second entity is robot
            //In addition, if the primitive type is LINESEGMENT, then two additional fields should be displayed in the GUI for the user 
            // line, point1 and point2.

            //Fill the shared fields (primitive types)
            ui->constraint_first_primitive_type_comboBox->setCurrentText(QString::fromStdString(v->entity_environment_primitive_type));
            ui->constraint_second_primitive_type_comboBox->setCurrentText(QString::fromStdString(v->entity_robot_primitive_type));

            // The first combobox is always to be filled with the first entity name
            // If entity is of type LINESEGMENT, then two additional comboboxes are filled with the second and third entity names
            ui->constraint_first_entity_comboBox->addItems(environment_entity_names_);
            ui->constraint_first_entity_comboBox->setCurrentText(QString::fromStdString(v->entity_environment[0]));
            ui->constraint_second_entity_comboBox->addItems(robot_entity_names_);
            ui->constraint_second_entity_comboBox->setCurrentText(QString::fromStdString(v->entity_robot[0]));
            
            // If the environment primitive type is not LINESEGMENT. Primitive uses only one entity, 
            //so fill the first entity combobox only (done above) and hide the additional fields for the second and third entity names.
            if (v->entity_environment_primitive_type != "LINESEGMENT")
            {
            ui->constraint_first_entityQWidget->setHidden(true);
            ui->constraint_first_entity_label->setHidden(true);
            } 
            else{
            // if the environment primitive type is LINESEGMENT, then two additional fields should be displayed in the GUI for the user 
            // and filled with the corresponding entity names 
            ui->constraint_first_entityQWidget->setHidden(false);
            ui->constraint_first_entity_label->setHidden(false);
            
            const VFIConfigurationFile::ENVIRONMENT_ENTITY* environment_entity_line = rce_.find_environment_entity(v->entity_environment[0]);
            if (!environment_entity_line) {
                std::cerr << "Environment entity with name '" << v->entity_environment[0] << "' not found." << std::endl;
                return; // If the environment entity is not found, exit the function
            }
            const QStringList entities_on_line = find_entities_on_line(*environment_entity_line);
            ui->constraint_first_entity_comboBox_2->addItems(entities_on_line);
            ui->constraint_first_entity_comboBox_2->setCurrentText(QString::fromStdString(v->entity_environment[1]));
            ui->constraint_first_entity_comboBox_3->addItems(entities_on_line);
            ui->constraint_first_entity_comboBox_3->setCurrentText(QString::fromStdString(v->entity_environment[2]));
            }

            // The same logic applies to the robot primitive type, if it is not LINESEGMENT, only one entity is used, otherwise two entities are used.
            if (v->entity_robot_primitive_type != "LINESEGMENT")
            {
            ui->constraint_second_entityQWidget->setHidden(true);
            ui->constraint_second_entity_label->setHidden(true);
            }
            else{
            // if the robot primitive type is LINESEGMENT, then two additional fields should be displayed in the GUI for the user 
            // and filled with the corresponding entity names from the document.
            ui->constraint_second_entityQWidget->setHidden(false);
            ui->constraint_second_entity_label->setHidden(false);

            const VFIConfigurationFile::ROBOT_ENTITY* robot_entity_line = rce_.find_robot_entity(v->entity_robot[0]);
            if (!robot_entity_line) {
                std::cerr << "Robot entity with name '" << v->entity_robot[0] << "' not found." << std::endl;
                return; // If the robot entity is not found, exit the function
            }
            const QStringList entities_on_line = find_entities_on_line(*robot_entity_line);
            ui->constraint_second_entity_comboBox_2->addItems(entities_on_line);
            ui->constraint_second_entity_comboBox_2->setCurrentText(QString::fromStdString(v->entity_robot[1]));
            ui->constraint_second_entity_comboBox_3->addItems(entities_on_line);
            ui->constraint_second_entity_comboBox_3->setCurrentText(QString::fromStdString(v->entity_robot[2]));
            }   
        }else if (const auto* v=std::get_if<VFIConfigurationFile::ROBOT_TO_ROBOT_DATA_V3>(vfi_ptr))
        {   
            //If it is ROBOT_TO_ROBOT_DATA, both entities are robot 

            ui->constraint_first_primitive_type_comboBox->setCurrentText(QString::fromStdString(v->entity_one_primitive_type));
            ui->constraint_second_primitive_type_comboBox->setCurrentText(QString::fromStdString(v->entity_two_primitive_type));

            ui->constraint_first_entity_comboBox->addItems(robot_entity_names_);
            ui->constraint_first_entity_comboBox->setCurrentText(QString::fromStdString(v->entity_one[0]));
            ui->constraint_second_entity_comboBox->addItems(robot_entity_names_);
            ui->constraint_second_entity_comboBox->setCurrentText(QString::fromStdString(v->entity_two[0]));

             // If the environment primitive type is not LINESEGMENT. Primitive uses only one entity, 
            //so fill the first entity combobox only
            if (v->entity_one_primitive_type != "LINESEGMENT")
            {
            ui->constraint_first_entityQWidget->setHidden(true);
            ui->constraint_first_entity_label->setHidden(true);

            } 
            else{
            // if the environment primitive type is LINESEGMENT, then two additional fields should be displayed in the GUI for the user 
            // and filled with the corresponding entity names from the document.
            ui->constraint_first_entityQWidget->setHidden(false);
            ui->constraint_first_entity_label->setHidden(false);
    
            ui->constraint_first_entity_comboBox_2->addItem(QString::fromStdString(v->entity_one[1]));
            ui->constraint_first_entity_comboBox_3->addItem(QString::fromStdString(v->entity_one[2]));
            }

            // The same logic applies to the robot primitive type, if it is not LINESEGMENT, only one entity is used, otherwise two entities are used.
            if (v->entity_two_primitive_type != "LINESEGMENT")
            {
            ui->constraint_second_entityQWidget->setHidden(true);
            ui->constraint_second_entity_label->setHidden(true);
            }
            else{
            // if the robot primitive type is LINESEGMENT, then two additional fields should be displayed in the GUI for the user 
            // and filled with the corresponding entity names from the document.
            ui->constraint_second_entityQWidget->setHidden(false);
            ui->constraint_second_entity_label->setHidden(false);
            ui->constraint_second_entity_comboBox_2->addItem(QString::fromStdString(v->entity_two[1]));
            ui->constraint_second_entity_comboBox_3->addItem(QString::fromStdString(v->entity_two[2]));
            }
        }       
}

void MainWindow::vfi_type_comboBox_changed(QString vfi_type){
    //Triggered when user changes vfi type using respective comboBox
    //It is included to ensure that correct entity names are displayed in the first entity combobox when user changes vfi type
    if (vfi_type == VFI_TYPES[0]) //ENVIRONMENT_TO_ROBOT
    {
        ui->constraint_first_entity_comboBox->clear();
        ui->constraint_first_entity_comboBox->addItems(environment_entity_names_);
    }
    else if (vfi_type == VFI_TYPES[1]) //ROBOT_TO_ROBOT
    {
        ui->constraint_first_entity_comboBox->clear();
        ui->constraint_first_entity_comboBox->addItems(robot_entity_names_);
    }
}

void MainWindow::constraint_first_primitive_type_comboBox_changed(QString primitive_type){
    //Triggered when user changes constraint primitive type using respective comboBox
    // If the primitive type is LINESEGMENT, then two additional fields should be displayed in the GUI for the user 
    // line, poin1 and point2. It is handled by hiding/showing respective fields
    if (primitive_type=="LINESEGMENT")
    {
        ui->constraint_first_entityQWidget->setHidden(false);
        ui->constraint_first_entity_label->setHidden(false);
    }
    else
    {
        ui->constraint_first_entityQWidget->setHidden(true);
        ui->constraint_first_entity_label->setHidden(true);
    }
}

void MainWindow::constraint_second_primitive_type_comboBox_changed(QString primitive_type){
     //Triggered when user changes constraint primitive type using respective comboBox
    // If the primitive type is LINESEGMENT, then two additional fields should be displayed in the GUI for the user 
    // line, poin1 and point2. It is handled by hiding/showing respective fields
    if (primitive_type=="LINESEGMENT")
    {
        ui->constraint_second_entityQWidget->setHidden(false);
        ui->constraint_second_entity_label->setHidden(false);
    }
    else
    {
        ui->constraint_second_entityQWidget->setHidden(true);
        ui->constraint_second_entity_label->setHidden(true);
    }
}

void MainWindow::refresh_config_file()
{
    //Refreshes data whenever a change is made by user in the GUI.
    config_document_ = rce_.get_document(); //Get a updated copy of the document from the rce_ object
    robot_entity_names_ = vec_to_qstringlist(rce_.get_robot_entity_names()); //Update the robot entity QStringList names  
    environment_entity_names_ = vec_to_qstringlist(rce_.get_environment_entity_names()); //Update the environment entity QStringList names 
    constraint_tags_ = vec_to_qstringlist(rce_.get_constraint_tags()); //Update the constraint QStringList tags 
    //Always call the constraint_comboBox_changed function because a change in robot entities, environment entities or constraints 
    //can affect the currently selected constraint and its data. This ensures that the GUI fields are always in sync with the underlying data.
    constraint_comboBox_changed(ui->constraint_comboBox->currentText());
}

void MainWindow::robot_entity_enable_toggled(bool checked)
{
    ui->robot_entityInfoGroupBox->setEnabled(checked);
    ui->robot_entity_replace_deleteQwidget->setVisible(checked);
}
void MainWindow::environment_entity_enable_toggled(bool checked)
{   ui->environment_entity_replace_deleteQwidget->setVisible(checked);
    ui->environment_entityInfoGroupBox->setEnabled(checked);
}
void MainWindow::constraint_enable_toggled(bool checked)
{
    ui->constraint_replace_deleteQwidget->setVisible(checked);
    ui->constraint_info_GroupBox->setEnabled(checked);
}

void MainWindow::robot_entity_replace_button_clicked()
{
    //Triggered when user clicks the replace button for robot entity
    QString entity_name = ui->robot_entity_comboBox->currentText();

    //Create a new robot entity object and fill it with the data from the GUI fields
    VFIConfigurationFile::ROBOT_ENTITY robot_entity;
    robot_entity.name = ui->robot_entity_name_lineEdit->text().toStdString();
    robot_entity.robot_index = ui->robot_entity_robot_index_spinBox->value();
    robot_entity.joint_index = ui->robot_entity_joint_index_spinBox->value();
    robot_entity.offset.translation[0] = ui->robot_entity_translation_x_doubleSpinBox->value();
    robot_entity.offset.translation[1] = ui->robot_entity_translation_y_doubleSpinBox->value();
    robot_entity.offset.translation[2] = ui->robot_entity_translation_z_doubleSpinBox->value();
    robot_entity.offset.rotation[0] = ui->robot_entity_rotation_w_doubleSpinBox->value();
    robot_entity.offset.rotation[1] = ui->robot_entity_rotation_x_doubleSpinBox->value();
    robot_entity.offset.rotation[2] = ui->robot_entity_rotation_y_doubleSpinBox->value();
    robot_entity.offset.rotation[3] = ui->robot_entity_rotation_z_doubleSpinBox->value();
    robot_entity.attached_direction = ui->robot_entity_attached_direction_comboBox->currentText().toStdString();
    // Use the rce_ to update the robot entity in the document
    try{

    rce_.replace_robot_entity(entity_name.toStdString(), robot_entity);

    }
    catch(const std::exception& e){
       QMessageBox::critical(
            this,
            "Configuration Error",
            QString::fromStdString(e.what())
        );

        return;
    }

    refresh_config_file();
    const int selected_robot_index = ui->robot_entity_comboBox->currentIndex();
    ui->robot_entity_comboBox->setItemText(selected_robot_index, ui->robot_entity_name_lineEdit->text());
}
void MainWindow::robot_entity_delete_button_clicked()
{
    //Triggered when user clicks the delete button for robot entity. Note that if the robot entity is used in any constraint, 
    //it will not be deleted and an error message will be shown to the user.
    QString robot_entity_name = ui->robot_entity_comboBox->currentText();
    try{
        rce_.remove_entity(robot_entity_name.toStdString());
    }
    catch(const std::exception& e){
        QMessageBox::critical(
            this,
            "Configuration Error",
            QString::fromStdString(e.what())
        );

        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Delete Robot Entity",
        "Are you sure you want to delete the robot entity '" + robot_entity_name + "'?",
        QMessageBox::Yes | QMessageBox::No
    );
    if (reply == QMessageBox::Yes) {
        refresh_config_file();
    }
}
void MainWindow::environment_entity_replace_button_clicked()
{
    //Triggered when user clicks the replace button for environment entity
    QString entity_name = ui->environment_entity_comboBox->currentText();

    //Create a new environment entity object and fill it with the data from the GUI fields
    VFIConfigurationFile::ENVIRONMENT_ENTITY environment_entity;
    environment_entity.name = ui->environment_entity_name_lineEdit->text().toStdString();
    environment_entity.pose.translation[0] = ui->environment_entity_translation_x_doubleSpinBox->value();
    environment_entity.pose.translation[1] = ui->environment_entity_translation_y_doubleSpinBox->value();
    environment_entity.pose.translation[2] = ui->environment_entity_translation_z_doubleSpinBox->value();
    environment_entity.pose.rotation[0] = ui->environment_entity_rotation_w_doubleSpinBox->value();
    environment_entity.pose.rotation[1] = ui->environment_entity_rotation_x_doubleSpinBox->value();
    environment_entity.pose.rotation[2] = ui->environment_entity_rotation_y_doubleSpinBox->value();
    environment_entity.pose.rotation[3] = ui->environment_entity_rotation_z_doubleSpinBox->value();
    environment_entity.attached_direction = ui->environment_entity_attached_direction_comboBox->currentText().toStdString();
    // Use the rce_ to update the environment entity in the document
    try{
        rce_.replace_environment_entity(entity_name.toStdString(), environment_entity);
    }
    catch(const std::exception& e){
        QMessageBox::critical(
            this,
            "Configuration Error",
            QString::fromStdString(e.what())
        );

        return;
    }

    refresh_config_file();
    const int selected_environment_index = ui->environment_entity_comboBox->currentIndex();
    ui->environment_entity_comboBox->setItemText(selected_environment_index, ui->environment_entity_name_lineEdit->text());
}
void MainWindow::environment_entity_delete_button_clicked()
{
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
            refresh_config_file();
            const int selected_environment_index = ui->environment_entity_comboBox->currentIndex();
            ui->environment_entity_comboBox->removeItem(selected_environment_index);
            
        }
}
void MainWindow::constraint_replace_button_clicked()
{
    //Triggered when user clicks the replace button for constraint
    QString constraint_tag = ui->constraint_comboBox->currentText();
    const VFIConfigurationFile::DataV3 constraint_data;

}
void MainWindow::constraint_delete_button_clicked()
{
    //Triggered when user clicks the delete button for constraint
    QString constraint_tag = ui->constraint_comboBox->currentText();
    // try{
    //     rce_.remove_constraint(constraint_tag.toStdString());
    // }
    // catch(const std::exception& e){
    //     QMessageBox::critical(
    //         this,
    //         "Configuration Error",
    //         QString::fromStdString(e.what())
    //     );

    //     return;
    // }
    // refresh_config_file();
}

/**
 * @brief MainWindow::find_environment_entities_on_line returns a vector of environment entity names that are on the same line as the given environment entity.
 * @param environment_entity_line The environment entity to check
 * @return QStringList of environment entity names that are on the same line
 */
QStringList MainWindow::find_entities_on_line(const VFIConfigurationFile::ENVIRONMENT_ENTITY& entity_line)
{
    //This function mainly used for checking points on LINESEGMENT primitive type. 
    //it finds all environment entities that are on the same line as the given environment entity (possible end/starts for line segment).
    QStringList entities_on_line;
    for (const auto& entity : config_document_.environment_entities)
    {   
        if(QString::fromStdString(entity.name) == QString::fromStdString(entity_line.name))
        {
            continue; // Skip the entity itself
        }
        if (is_point_on_line(entity_line.pose, entity_line.attached_direction, entity.pose))
        {
            entities_on_line.push_back(QString::fromStdString(entity.name));
        }
    }
    return entities_on_line;
}
/**
 * @brief MainWindow::find_robot_entities_on_line returns a vector of robot entity names that are on the same line as the given robot entity.
 * @param robot_entity_line The robot entity to check
 * @return QStringList of robot entity names that are on the same line
 */
QStringList  MainWindow::find_entities_on_line(const VFIConfigurationFile::ROBOT_ENTITY& entity_line)
{
    QStringList entities_on_line;
    for (const auto& entity : config_document_.robot_entities)
    {
        if(QString::fromStdString(entity.name) == QString::fromStdString(entity_line.name))
        {
            continue; // Skip the entity itself
        }
        if(entity_line.robot_index != entity.robot_index || entity_line.joint_index != entity.joint_index)
        {
            continue; // Skip if robot and joint indexes are different since offsets are relative to the same robot and joint
        }
        if (is_point_on_line(entity_line.offset, entity_line.attached_direction, entity.offset))
        {
            entities_on_line.push_back(QString::fromStdString(entity.name));
        }
    }
    return entities_on_line;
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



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

#include "constraint_panel.h"
#include "./ui_constraint_panel.h"

namespace {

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
 * @brief ConstraintPanel::ConstraintPanel  ctor of the class
 * @param parent
 * @param rce

 */
ConstraintPanel::ConstraintPanel(RobotConstraintEditor& rce, QWidget *parent)
    : QWidget{parent}
    , ui{new Ui::ConstraintPanel}
    , rce_(rce)
    , PRIMITIVE_TYPES(gui_utils::vec_to_qstringlist(VFIConfigurationFileV3::get_valid_primitive_types()))
    , DIRECTIONS(gui_utils::vec_to_qstringlist(VFIConfigurationFileV3::get_valid_directions()))
    , VFI_TYPES(gui_utils::vec_to_qstringlist(VFIConfigurationFileV3::get_valid_vfi_types()))
{
    ui->setupUi(this);

    ui->constraint_enable_checkBox->setVisible(false);
    ui->constraint_enable_checkBox->setChecked(false);
    
    constraint_enable_toggled(false);
    _connect_signal_to_slots();
}

/**
 * @brief ConstraintPanel::~ConstraintPanel destructor of the class
 */
ConstraintPanel::~ConstraintPanel()
{
    delete ui;
}

/**
 * @brief ConstraintPanel::_connect_signal_to_slots connects the signals to their
 *                                             corresponding slots. This method must be called in the ctor
 *                                             of the class.https://doc.qt.io/qt-6/signalsandslots.html
 */
void ConstraintPanel::_connect_signal_to_slots()
{
    QObject::connect(ui->constraint_comboBox, &QComboBox::currentTextChanged, this, &ConstraintPanel::constraint_comboBox_changed);
    QObject::connect(ui->constraint_enable_checkBox, &QCheckBox::toggled, this, &ConstraintPanel::constraint_enable_toggled);
    QObject::connect(ui->constraint_replaceQPushButton, &QPushButton::clicked, this, &ConstraintPanel::constraint_replace_button_clicked);
    QObject::connect(ui->constraint_deleteQPushButton, &QPushButton::clicked, this, &ConstraintPanel::constraint_delete_button_clicked);

    QObject::connect(ui->constraint_vfi_type_comboBox, &QComboBox::currentTextChanged, this, &ConstraintPanel::vfi_type_comboBox_changed);
    QObject::connect(ui->constraint_first_primitive_type_comboBox, &QComboBox::currentTextChanged, this, &ConstraintPanel::constraint_first_primitive_type_comboBox_changed);
    QObject::connect(ui->constraint_second_primitive_type_comboBox, &QComboBox::currentTextChanged, this, &ConstraintPanel::constraint_second_primitive_type_comboBox_changed);

   

}

void ConstraintPanel::fill_comboboxes()
{
    
     //Fill combobox for the constraints
    ui->constraint_comboBox->clear();
    ui->constraint_comboBox->addItem("Select a constraint");
    ui->constraint_comboBox->addItems(gui_utils::vec_to_qstringlist(rce_.get_constraint_tags()));
    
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

void ConstraintPanel::constraint_comboBox_changed(QString constraint_tag)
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
        
        //First, clear the constraint comboboxes 
        clear_contraint_comboBoxes();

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
            ui->constraint_first_entity_comboBox->addItems(gui_utils::vec_to_qstringlist(rce_.get_environment_entity_names()));
            ui->constraint_first_entity_comboBox->setCurrentText(QString::fromStdString(v->entity_environment[0]));
            ui->constraint_second_entity_comboBox->addItems(gui_utils::vec_to_qstringlist(rce_.get_robot_entity_names()));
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

            ui->constraint_first_entity_comboBox->addItems(gui_utils::vec_to_qstringlist(rce_.get_robot_entity_names()));
            ui->constraint_first_entity_comboBox->setCurrentText(QString::fromStdString(v->entity_one[0]));
            ui->constraint_second_entity_comboBox->addItems(gui_utils::vec_to_qstringlist(rce_.get_robot_entity_names()));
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

void ConstraintPanel::vfi_type_comboBox_changed(QString vfi_type){
    //Triggered when user changes vfi type using respective comboBox
    //It is included to ensure that correct entity names are displayed in the first entity combobox when user changes vfi type
    if (vfi_type == VFI_TYPES[0]) //ENVIRONMENT_TO_ROBOT
    {
        ui->constraint_first_entity_comboBox->clear();
        ui->constraint_first_entity_comboBox->addItems(gui_utils::vec_to_qstringlist(rce_.get_environment_entity_names()));
    }
    else if (vfi_type == VFI_TYPES[1]) //ROBOT_TO_ROBOT
    {
        ui->constraint_first_entity_comboBox->clear();
        ui->constraint_first_entity_comboBox->addItems(gui_utils::vec_to_qstringlist(rce_.get_robot_entity_names()));
    }
}

void ConstraintPanel::constraint_first_primitive_type_comboBox_changed(QString primitive_type){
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

void ConstraintPanel::constraint_second_primitive_type_comboBox_changed(QString primitive_type){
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


void ConstraintPanel::constraint_enable_toggled(bool checked)
{
    ui->constraint_replace_deleteQwidget->setVisible(checked);
    ui->constraint_info_GroupBox->setEnabled(checked);
}


void ConstraintPanel::reload_data()
{   
    fill_comboboxes();
}

void ConstraintPanel::constraint_replace_button_clicked()
{
    //Triggered when user clicks the replace button for constraint
    QString constraint_tag = ui->constraint_comboBox->currentText();
    const VFIConfigurationFile::DataV3 constraint_data;

    // Use the constraint_data to update the constraint in the configuration file
    // For example:
    // rce_.update_constraint(constraint_tag.toStdString(), constraint_data);

}
void ConstraintPanel::constraint_delete_button_clicked()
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
 * @brief ConstraintPanel::find_environment_entities_on_line returns a vector of environment entity names that are on the same line as the given environment entity.
 * @param environment_entity_line The environment entity to check
 * @return QStringList of environment entity names that are on the same line
 */
QStringList ConstraintPanel::find_entities_on_line(const VFIConfigurationFile::ENVIRONMENT_ENTITY& entity_line)
{
    //This function mainly used for checking points on LINESEGMENT primitive type. 
    //it finds all environment entities that are on the same line as the given environment entity (possible end/starts for line segment).
    QStringList entities_on_line;
    for (const auto& entity : rce_.get_document().environment_entities)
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
 * @brief ConstraintPanel::find_robot_entities_on_line returns a vector of robot entity names that are on the same line as the given robot entity.
 * @param robot_entity_line The robot entity to check
 * @return QStringList of robot entity names that are on the same line
 */
QStringList  ConstraintPanel::find_entities_on_line(const VFIConfigurationFile::ROBOT_ENTITY& entity_line)
{
    QStringList entities_on_line;
    for (const auto& entity : rce_.get_document().robot_entities)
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

void ConstraintPanel::clear_contraint_comboBoxes()
{
    //All entities except for LINESEGMENT have only one entity, constraint_first_entity_comboBox and constraint_second_entity_comboBox 
    //are cleared and filled with the entity names from the document.
    ui->constraint_first_entity_comboBox->clear();
    ui->constraint_second_entity_comboBox->clear();

    //Following comboboxes are only used if the constraint primitive type is LINESEGMENT, otherwise they are cleared and left empty.
    ui->constraint_first_entity_comboBox_2->clear();
    ui->constraint_second_entity_comboBox_2->clear();
    ui->constraint_first_entity_comboBox_3->clear();
    ui->constraint_second_entity_comboBox_3->clear();
}

void ConstraintPanel::fill_first_entity(const QString& entity_type)
{
    
}
   




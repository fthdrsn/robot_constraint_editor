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

#include "constraint_info_form.h"
#include "./ui_constraint_info_form.h"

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
 * @brief ConstraintInfoForm::ConstraintInfoForm  ctor of the class
 * @param parent
 * @param rce

 */
ConstraintInfoForm::ConstraintInfoForm(const RobotConstraintEditor& rce, QWidget *parent)
    : QWidget{parent}
    , ui{new Ui::ConstraintInfoForm}
    , rce_(rce)
    , PRIMITIVE_TYPES(gui_utils::vec_to_qstringlist(VFIConfigurationFileV3::get_valid_primitive_types()))
    , DIRECTIONS(gui_utils::vec_to_qstringlist(VFIConfigurationFileV3::get_valid_directions()))
    , VFI_TYPES(gui_utils::vec_to_qstringlist(VFIConfigurationFileV3::get_valid_vfi_types()))
{
    ui->setupUi(this);
    first_entity_widgets_ = {ui->constraint_first_entity_comboBox, 
                             ui->constraint_first_primitive_type_comboBox,
                             ui->constraint_first_entity_comboBox_2, 
                             ui->constraint_first_entity_comboBox_3, 
                             ui->constraint_first_entityQWidget, 
                             ui->constraint_first_entity_label};
    second_entity_widgets_ = {ui->constraint_second_entity_comboBox, 
                              ui->constraint_second_primitive_type_comboBox,
                              ui->constraint_second_entity_comboBox_2, 
                              ui->constraint_second_entity_comboBox_3, 
                              ui->constraint_second_entityQWidget, 
                              ui->constraint_second_entity_label};

    _connect_signal_to_slots();
    fill_fixed_comboboxes();
}

/**
 * @brief ConstraintInfoForm::~ConstraintInfoForm destructor of the class
 */
ConstraintInfoForm::~ConstraintInfoForm()
{
    delete ui;
}

/**
 * @brief ConstraintInfoForm::_connect_signal_to_slots connects the signals to their
 *                                             corresponding slots. This method must be called in the ctor
 *                                             of the class.https://doc.qt.io/qt-6/signalsandslots.html
 */
void ConstraintInfoForm::_connect_signal_to_slots()
{
    QObject::connect(ui->constraint_vfi_type_comboBox, &QComboBox::currentTextChanged, this, &ConstraintInfoForm::vfi_type_comboBox_changed);
    QObject::connect(first_entity_widgets_.primitive_type, &QComboBox::currentTextChanged, this, &ConstraintInfoForm::constraint_first_primitive_type_comboBox_changed);
    QObject::connect(second_entity_widgets_.primitive_type, &QComboBox::currentTextChanged, this, &ConstraintInfoForm::constraint_second_primitive_type_comboBox_changed);
    QObject::connect(first_entity_widgets_.main_entity, &QComboBox::currentTextChanged, this, &ConstraintInfoForm::constraint_first_entity_comboBox_changed);
    QObject::connect(second_entity_widgets_.main_entity, &QComboBox::currentTextChanged, this, &ConstraintInfoForm::constraint_second_entity_comboBox_changed);
}

void ConstraintInfoForm::set_constraint(const VFIConfigurationFile::DataV3& vfi)
{   
    
    QSignalBlocker blocker_first_primitive(first_entity_widgets_.primitive_type);
    QSignalBlocker blocker_second_primitive(second_entity_widgets_.primitive_type);
    QSignalBlocker blocker_vfi_type(ui->constraint_vfi_type_comboBox);
   
    init_constraint_panel();
     
    fill_common_constraint_fields(vfi); //Fill the common fields of the constraint panel with the data from the selected constraint
    //Lambda will be complied for ROBOT_TO_ROBOT_DATA_V3 and ENVIRONMENT_TO_ROBOT_DATA_V3 types. 
    //It will call the appropriate fill_entity function based on the type of the constraint.
    std::visit([this](const auto& data) {fill_entity(data); }, vfi);
    
}

void ConstraintInfoForm::vfi_type_comboBox_changed(QString vfi_type){
    //Triggered when user changes vfi type using respective comboBox
    //It is included to ensure that correct entity names are displayed in the first entity combobox when user changes vfi type
   
    QSignalBlocker blocker_first_main(first_entity_widgets_.main_entity);

    if (vfi_type == VFI_TYPES[0]) //ENVIRONMENT_TO_ROBOT
    {
        gui_utils::set_combobox_items(first_entity_widgets_.main_entity, gui_utils::vec_to_qstringlist(rce_.get_environment_entity_names()), {});
    }
    else if (vfi_type == VFI_TYPES[1]) //ROBOT_TO_ROBOT
    {
        gui_utils::set_combobox_items(first_entity_widgets_.main_entity, gui_utils::vec_to_qstringlist(rce_.get_robot_entity_names()), {});
    }
    constraint_first_entity_comboBox_changed(first_entity_widgets_.main_entity->currentText());

}

void ConstraintInfoForm::constraint_first_primitive_type_comboBox_changed(QString primitive_type){
    //Triggered when user changes constraint primitive type using respective comboBox
    // If the primitive type is LINESEGMENT, then two additional fields should be displayed in the GUI for the user 
    // line, poin1 and point2. It is handled by hiding/showing respective fields
   
    if (primitive_type!="LINESEGMENT")
    {
        first_entity_widgets_.point_rows->setHidden(true);
        first_entity_widgets_.point_label->setHidden(true);
        return;
    }
    const QString main_entity_name = first_entity_widgets_.main_entity->currentText();
    const QString vfi_type = ui->constraint_vfi_type_comboBox->currentText();
    
    if(vfi_type == VFI_TYPES[0]) //ENVIRONMENT_TO_ROBOT
    {
        const VFIConfigurationFile::ENVIRONMENT_ENTITY* main_entity = rce_.find_environment_entity(main_entity_name.toStdString());
        if(!main_entity)
        {
            std::cerr << "Main entity with name '" << main_entity_name.toStdString() << "' not found." << std::endl;
            return; // If the entity is not found, exit the function
        }
        fill_linesegment_extra_entities(first_entity_widgets_, find_entities_on_line(*main_entity), {}, {});

    }else if(vfi_type == VFI_TYPES[1]) //ROBOT_TO_ROBOT
    {
        const VFIConfigurationFile::ROBOT_ENTITY* main_entity = rce_.find_robot_entity(main_entity_name.toStdString());
        if(!main_entity)
        {
            std::cerr << "Main entity with name '" << main_entity_name.toStdString() << "' not found." << std::endl;
            return; // If the entity is not found, exit the function
        }
        fill_linesegment_extra_entities(first_entity_widgets_, find_entities_on_line(*main_entity), {}, {});
    
    }
    
}

void ConstraintInfoForm::constraint_second_primitive_type_comboBox_changed(QString primitive_type){
     //Triggered when user changes constraint primitive type using respective comboBox
    // If the primitive type is LINESEGMENT, then two additional fields should be displayed in the GUI for the user 
    // line, poin1 and point2. It is handled by hiding/showing respective fields
     if (primitive_type!="LINESEGMENT")
     {
         second_entity_widgets_.point_rows->setHidden(true);
         second_entity_widgets_.point_label->setHidden(true);
         return;
     }
    
    const QString main_entity_name = second_entity_widgets_.main_entity->currentText();
    const VFIConfigurationFile::ROBOT_ENTITY* main_entity = rce_.find_robot_entity(main_entity_name.toStdString());
    if(!main_entity)
    {
        std::cerr << "Main entity with name '" << main_entity_name.toStdString() << "' not found." << std::endl;
        return; // If the entity is not found, exit the function
    }
    fill_linesegment_extra_entities(second_entity_widgets_, find_entities_on_line(*main_entity), {}, {});
    
}

void ConstraintInfoForm::constraint_first_entity_comboBox_changed(QString entity_name)
{
    //Triggered when user changes first entity using respective comboBox
    const QString primitive_type = first_entity_widgets_.primitive_type->currentText();
    constraint_first_primitive_type_comboBox_changed(primitive_type);
}
void ConstraintInfoForm::constraint_second_entity_comboBox_changed(QString entity_name)
{
    //Triggered when user changes second entity using respective comboBox
    const QString primitive_type = second_entity_widgets_.primitive_type->currentText();
    constraint_second_primitive_type_comboBox_changed(primitive_type);
}

/**
 * @brief ConstraintInfoForm::get_constraint gets the data for the constraint
 * @return the constraint data
 */
VFIConfigurationFile::DataV3 ConstraintInfoForm::get_constraint() const
{
   QString vfi_type = ui->constraint_vfi_type_comboBox->currentText();
    if(vfi_type== "ENVIRONMENT_TO_ROBOT") //ENVIRONMENT_TO_ROBOT
    {
        VFIConfigurationFile::ENVIRONMENT_TO_ROBOT_DATA_V3 constraint_data;
      
        read_common_constraint_fields(constraint_data);
        constraint_data.entity_environment_primitive_type = first_entity_widgets_.primitive_type->currentText().toStdString();
        constraint_data.entity_environment = get_entity_names_by_primitive_type(first_entity_widgets_);
        constraint_data.entity_robot_primitive_type = second_entity_widgets_.primitive_type->currentText().toStdString();
        constraint_data.entity_robot =get_entity_names_by_primitive_type(second_entity_widgets_);
    
        return constraint_data;
    }
    else if(vfi_type== "ROBOT_TO_ROBOT") //ROBOT_TO_ROBOT
    {
        VFIConfigurationFile::ROBOT_TO_ROBOT_DATA_V3 constraint_data;
        read_common_constraint_fields(constraint_data);
        constraint_data.entity_one_primitive_type = first_entity_widgets_.primitive_type->currentText().toStdString();
        constraint_data.entity_one = get_entity_names_by_primitive_type(first_entity_widgets_);
        constraint_data.entity_two_primitive_type = second_entity_widgets_.primitive_type->currentText().toStdString();
        constraint_data.entity_two = get_entity_names_by_primitive_type(second_entity_widgets_);

        return constraint_data;
        
    }
    throw std::logic_error("Unknown VFI type: " + vfi_type.toStdString());
}


/**
 * @brief ConstraintInfoForm::find_environment_entities_on_line returns a vector of environment entity names that are on the same line as the given environment entity.
 * @param environment_entity_line The environment entity to check
 * @return QStringList of environment entity names that are on the same line
 */
QStringList ConstraintInfoForm::find_entities_on_line(const VFIConfigurationFile::ENVIRONMENT_ENTITY& entity_line) const
{
    //This function mainly used for checking points on LINESEGMENT primitive type. 
    //it finds all environment entities that are on the same line as the given environment entity (possible end/starts for line segment).
    QStringList entities_on_line;
    for (const auto& entity : rce_.get_document().environment_entities)
    {   
        if(entity.name== entity_line.name)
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
 * @brief ConstraintInfoForm::find_robot_entities_on_line returns a vector of robot entity names that are on the same line as the given robot entity.
 * @param robot_entity_line The robot entity to check
 * @return QStringList of robot entity names that are on the same line
 */
QStringList  ConstraintInfoForm::find_entities_on_line(const VFIConfigurationFile::ROBOT_ENTITY& entity_line) const
{
    QStringList entities_on_line;
    for (const auto& entity : rce_.get_document().robot_entities)
    {
        if(entity.name == entity_line.name)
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
 * @brief ConstraintInfoForm::fill_fixed_comboboxes fills the fixed comboboxes in the GUI with the valid values for VFI types, directions, and primitive types.
 */
void ConstraintInfoForm::fill_fixed_comboboxes()
{
    
    QSignalBlocker blocker_first_primitive(first_entity_widgets_.primitive_type);
    QSignalBlocker blocker_second_primitive(second_entity_widgets_.primitive_type);
    QSignalBlocker blocker_vfi_type(ui->constraint_vfi_type_comboBox);
    init_constraint_panel();
    
    //Fill combobox for the VFI types
    gui_utils::set_combobox_items(ui->constraint_vfi_type_comboBox, VFI_TYPES, {});
    gui_utils::set_combobox_items(ui->constraint_direction_comboBox, DIRECTIONS, {});
    gui_utils::set_combobox_items(first_entity_widgets_.primitive_type, PRIMITIVE_TYPES, {});
    gui_utils::set_combobox_items(second_entity_widgets_.primitive_type, PRIMITIVE_TYPES, {});

}

/**
 * @brief ConstraintInfoForm::init_constraint_panel set the extra fields for line segment primitive type to be hidden. 
 */
void ConstraintInfoForm::init_constraint_panel()
{

    first_entity_widgets_.point_rows->setHidden(true);
    first_entity_widgets_.point_label->setHidden(true);

    second_entity_widgets_.point_rows->setHidden(true);
    second_entity_widgets_.point_label->setHidden(true);
}


/**
 * @brief ConstraintInfoForm::fill_common_constraint_fields fills the common constraint fields in the GUI based on the given VFIConfigurationFile::DataV3 constraint data.
 * @param vfi The VFIConfigurationFile::DataV3 constraint data
 */
void ConstraintInfoForm::fill_common_constraint_fields(const VFIConfigurationFile::DataV3& vfi)
{
    const VFIConfigurationFile::BASE_DATA& vfi_base = std::visit([](const auto& data) -> const VFIConfigurationFile::BASE_DATA& { return data; }, vfi);

    ui->constraint_tag_lineEdit->setText(QString::fromStdString(vfi_base.tag));
    ui->constraint_vfi_type_comboBox->setCurrentText(QString::fromStdString(vfi_base.vfi_type));
    ui->constraint_gain_doubleSpinBox->setValue(vfi_base.vfi_gain);
    ui->constraint_safe_distance_doubleSpinBox->setValue(vfi_base.safe_distance);
    ui->constraint_buffer_doubleSpinBox->setValue(vfi_base.buffer);
    ui->constraint_direction_comboBox->setCurrentText(QString::fromStdString(vfi_base.direction));
      
}

/**
 * @brief ConstraintInfoForm::read_common_constraint_fields reads the common constraint fields from the GUI and fills the given BASE_DATA structure.
 * @param vfi The BASE_DATA structure to fill with the common constraint fields from the GUI
 */
void ConstraintInfoForm::read_common_constraint_fields(VFIConfigurationFile::BASE_DATA& vfi) const
{
    vfi.tag = ui->constraint_tag_lineEdit->text().toStdString();
    vfi.vfi_type = ui->constraint_vfi_type_comboBox->currentText().toStdString();
    vfi.vfi_gain = ui->constraint_gain_doubleSpinBox->value();
    vfi.safe_distance = ui->constraint_safe_distance_doubleSpinBox->value();
    vfi.buffer = ui->constraint_buffer_doubleSpinBox->value();
    vfi.direction = ui->constraint_direction_comboBox->currentText().toStdString();
}

/**
 * @brief ConstraintInfoForm::get_entity_names_by_primitive_type returns a vector of entity names based on the primitive type.
 * @param entity_widgets The EntityDataWidgets containing the relevant combo boxes.
 * @return std::vector<std::string> of entity names based on the primitive type
 */
void ConstraintInfoForm::fill_entity(const VFIConfigurationFile::ENVIRONMENT_TO_ROBOT_DATA_V3& v)
{
     
    first_entity_widgets_.primitive_type->setCurrentText(QString::fromStdString(v.entity_environment_primitive_type));

    gui_utils::set_combobox_items(first_entity_widgets_.main_entity, gui_utils::vec_to_qstringlist(rce_.get_environment_entity_names()), QString::fromStdString(v.entity_environment[0]));
   
    if(v.entity_environment_primitive_type == "LINESEGMENT")
    {
    auto* environment_entity_line = rce_.find_environment_entity(v.entity_environment[0]);
    if (environment_entity_line) {
        const QStringList entities_on_line = find_entities_on_line(*environment_entity_line);
    fill_linesegment_extra_entities(first_entity_widgets_,entities_on_line, QString::fromStdString(v.entity_environment[1]), QString::fromStdString(v.entity_environment[2]));
    } else {
        std::cerr << "Environment entity with name '" << v.entity_environment[0] << "' not found." << std::endl;
    }
    
    }

    second_entity_widgets_.primitive_type->setCurrentText(QString::fromStdString(v.entity_robot_primitive_type));
    gui_utils::set_combobox_items(second_entity_widgets_.main_entity, gui_utils::vec_to_qstringlist(rce_.get_robot_entity_names()), QString::fromStdString(v.entity_robot[0]));

    if(v.entity_robot_primitive_type == "LINESEGMENT")
    {
    auto* robot_entity_line = rce_.find_robot_entity(v.entity_robot[0]);
    if (robot_entity_line) {
        const QStringList entities_on_line = find_entities_on_line(*robot_entity_line);
        fill_linesegment_extra_entities(second_entity_widgets_,entities_on_line, QString::fromStdString(v.entity_robot[1]), QString::fromStdString(v.entity_robot[2]));
    } else {
        std::cerr << "Robot entity with name '" << v.entity_robot[0] << "' not found." << std::endl;
    }
    }
}

/**
 * @brief ConstraintInfoForm::fill_entity fills the entity fields in the GUI based on the given ROBOT_TO_ROBOT_DATA_V3 constraint data.
 * It sets the primitive types and main entities for both first and second entities, and if the primitive type is LINESEGMENT, it also fills the point1 and point2 comboBoxes with the entities that are on the same line as the main entity.
 * @param v The ROBOT_TO_ROBOT_DATA_V3 constraint data
 */
void ConstraintInfoForm::fill_entity(const VFIConfigurationFile::ROBOT_TO_ROBOT_DATA_V3& v)
{
    first_entity_widgets_.primitive_type->setCurrentText(QString::fromStdString(v.entity_one_primitive_type));
    gui_utils::set_combobox_items(first_entity_widgets_.main_entity, gui_utils::vec_to_qstringlist(rce_.get_robot_entity_names()), QString::fromStdString(v.entity_one[0]));
  
    if(v.entity_one_primitive_type == "LINESEGMENT")
    {
    auto* robot_entity_line = rce_.find_robot_entity(v.entity_one[0]);
    if (robot_entity_line) {
        const QStringList entities_on_line = find_entities_on_line(*robot_entity_line);
    fill_linesegment_extra_entities(first_entity_widgets_,entities_on_line, QString::fromStdString(v.entity_one[1]), QString::fromStdString(v.entity_one[2]));
    } else {
        std::cerr << "Robot entity with name '" << v.entity_one[0] << "' not found." << std::endl;
    }
    }
    

    second_entity_widgets_.primitive_type->setCurrentText(QString::fromStdString(v.entity_two_primitive_type));
    gui_utils::set_combobox_items(second_entity_widgets_.main_entity, gui_utils::vec_to_qstringlist(rce_.get_robot_entity_names()), QString::fromStdString(v.entity_two[0]));

    if(v.entity_two_primitive_type == "LINESEGMENT")
    {
    auto* robot_entity_line = rce_.find_robot_entity(v.entity_two[0]);
    if (robot_entity_line) {
        const QStringList entities_on_line = find_entities_on_line(*robot_entity_line);
        fill_linesegment_extra_entities(second_entity_widgets_,entities_on_line, QString::fromStdString(v.entity_two[1]), QString::fromStdString(v.entity_two[2]));
    } else {
        std::cerr << "Robot entity with name '" << v.entity_two[0] << "' not found." << std::endl;
    }
    }
}

/**
 * @brief ConstraintInfoForm::fill_linesegment_extra_entities fills the extra fields for LINESEGMENT primitive type in the GUI.
 * It sets the point1 and point2 comboBoxes with the entities that are on the same line as the main entity (line entity).
 * @param entity_widgets The EntityDataWidgets containing the relevant combo boxes.
 * @param entities_on_line The list of entity names that are on the same line as the main entity.
 * @param point1 The name of the first point entity to be selected in the point1 comboBox.
 * @param point2 The name of the second point entity to be selected in the point2 comboBox.
 */
void ConstraintInfoForm::fill_linesegment_extra_entities(const EntityDataWidgets& entity_widgets, const QStringList& entities_on_line, const QString& point1, const QString& point2)
{
    entity_widgets.point_rows->setHidden(false);
    entity_widgets.point_label->setHidden(false);
    gui_utils::set_combobox_items(entity_widgets.point1, entities_on_line, point1);
    gui_utils::set_combobox_items(entity_widgets.point2, entities_on_line, point2);
}

/**
 * @brief ConstraintInfoForm::get_entity_names_by_primitive_type returns a vector of entity names based on the primitive type.
 * If the primitive type is LINESEGMENT, it returns the main entity and the two points. Otherwise, it returns only the main entity.
 * @param entity_widgets The EntityDataWidgets containing the relevant combo boxes.
 * @return std::vector<std::string> of entity names.
 */
std::vector<std::string> ConstraintInfoForm::get_entity_names_by_primitive_type(const EntityDataWidgets& entity_widgets) const
{
    if(entity_widgets.primitive_type->currentText() == "LINESEGMENT")
    {
        return {entity_widgets.main_entity->currentText().toStdString(), entity_widgets.point1->currentText().toStdString(), entity_widgets.point2->currentText().toStdString()};
    }
    else
    {
        return {entity_widgets.main_entity->currentText().toStdString()};
    }
}
/**
 * @brief ConstraintInfoForm::set_editable sets the form to be editable or not
 * @param checked true if the form should be editable, false otherwise
 */
void ConstraintInfoForm::set_editable(bool checked){
    ui->constraint_info_GroupBox->setEnabled(checked);
}

/**
 * @brief ConstraintInfoForm::clear clears the form and sets default values for the constraint fields.
 * It also calls set_constraint with default values to trigger the logic for filling the first and second entity comboboxes based on the vfi type.
 */

void ConstraintInfoForm::clear()
{
    // Fill the form with default values and call set_constraint
    // set_constraint is needed to be called to trigger the logic for filling the first and 
    // second entity comboboxes based on the vfi type.
    VFIConfigurationFile::ENVIRONMENT_TO_ROBOT_DATA_V3 default_constraint;
    default_constraint.tag = "";
    default_constraint.vfi_type = VFI_TYPES[0].toStdString(); // Default to ROBOT_TO_ROBOT
    default_constraint.vfi_gain = 0.0;
    default_constraint.safe_distance = 0.0;
    default_constraint.buffer = 0.0;
    default_constraint.direction = DIRECTIONS[0].toStdString(); // Default to first direction
    default_constraint.entity_environment_primitive_type = PRIMITIVE_TYPES[0].toStdString(); // Default to first primitive type
    default_constraint.entity_environment = {""}; // Default to empty entity name
    default_constraint.entity_robot_primitive_type = PRIMITIVE_TYPES[0].toStdString(); // Default to first primitive type
    default_constraint.entity_robot = {""};
    set_constraint(default_constraint);
    
}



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

    ui->constraint_enable_checkBox->setVisible(false);
    ui->constraint_enable_checkBox->setChecked(false);
    
    constraint_enable_toggled(false);
    _connect_signal_to_slots();
    fill_fixed_comboboxes();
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
    QObject::connect(first_entity_widgets_.main_entity, &QComboBox::currentTextChanged, this, &ConstraintPanel::constraint_first_entity_comboBox_changed);
    QObject::connect(second_entity_widgets_.main_entity, &QComboBox::currentTextChanged, this, &ConstraintPanel::constraint_second_entity_comboBox_changed);
}

void ConstraintPanel::fill_fixed_comboboxes()
{
    
  {
    QSignalBlocker blocker_main(ui->constraint_comboBox);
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
}

void ConstraintPanel::constraint_comboBox_changed(QString constraint_tag)
{   
    QSignalBlocker blocker_first_main(first_entity_widgets_.main_entity);
    QSignalBlocker blocker_second_main(second_entity_widgets_.main_entity);
    QSignalBlocker blocker_first_primitive(first_entity_widgets_.primitive_type);
    QSignalBlocker blocker_second_primitive(second_entity_widgets_.primitive_type);
    QSignalBlocker blocker_vfi_type(ui->constraint_vfi_type_comboBox);
   
    init_constraint_panel();

    if (constraint_tag == "Select a constraint")
        return;

    const auto* vfi_ptr = rce_.find_constraint(constraint_tag.toStdString()); //Find the constraint in the document and fill the GUI fields with its data
    if (!vfi_ptr) 
    {   
        std::cerr << "Constraint with tag '" << constraint_tag.toStdString() << "' not found." << std::endl;
        return; // If the constraint is not found, exit the function
    }

    fill_common_constraint_fields(*vfi_ptr); //Fill the common fields of the constraint panel with the data from the selected constraint
    //Lambda will be complied for ROBOT_TO_ROBOT_DATA_V3 and ENVIRONMENT_TO_ROBOT_DATA_V3 types. 
    //It will call the appropriate fill_entity function based on the type of the constraint.
    std::visit([this](const auto& data) {fill_entity(data); }, *vfi_ptr);
    
}

void ConstraintPanel::vfi_type_comboBox_changed(QString vfi_type){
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

void ConstraintPanel::constraint_first_primitive_type_comboBox_changed(QString primitive_type){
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


void ConstraintPanel::constraint_second_primitive_type_comboBox_changed(QString primitive_type){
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

void ConstraintPanel::constraint_first_entity_comboBox_changed(QString entity_name)
{
    //Triggered when user changes first entity using respective comboBox
    const QString primitive_type = first_entity_widgets_.primitive_type->currentText();
    constraint_first_primitive_type_comboBox_changed(primitive_type);
}
void ConstraintPanel::constraint_second_entity_comboBox_changed(QString entity_name)
{
    //Triggered when user changes second entity using respective comboBox
    const QString primitive_type = second_entity_widgets_.primitive_type->currentText();
    constraint_second_primitive_type_comboBox_changed(primitive_type);
}


void ConstraintPanel::constraint_enable_toggled(bool checked)
{
    ui->constraint_replace_deleteQwidget->setVisible(checked);
    ui->constraint_info_GroupBox->setEnabled(checked);
}

void ConstraintPanel::reload_data_inside(const QString& constraint_tag_to_reload)
{   
    QStringList constraint_tags = {"Select a constraint"};
    constraint_tags.append(gui_utils::vec_to_qstringlist(rce_.get_constraint_tags()));
    gui_utils::set_combobox_items(ui->constraint_comboBox, constraint_tags, constraint_tag_to_reload);
    ConstraintPanel::constraint_comboBox_changed(ui->constraint_comboBox->currentText());
}

void ConstraintPanel::reload_data()
{   
    reload_data_inside(ui->constraint_comboBox->currentText());
}



void ConstraintPanel::constraint_replace_button_clicked()
{
    //Triggered when user clicks the replace button for constraint
    QString constraint_tag = ui->constraint_comboBox->currentText();
    
    if(ui->constraint_vfi_type_comboBox->currentText()== VFI_TYPES[0]) //ENVIRONMENT_TO_ROBOT
    {
        VFIConfigurationFile::ENVIRONMENT_TO_ROBOT_DATA_V3 constraint_data;
      
        constraint_data.vfi_type = ui->constraint_vfi_type_comboBox->currentText().toStdString();
        constraint_data.safe_distance = ui->constraint_safe_distance_doubleSpinBox->value();
        constraint_data.buffer = ui->constraint_buffer_doubleSpinBox->value();
        constraint_data.vfi_gain = ui->constraint_gain_doubleSpinBox->value();
        constraint_data.direction = ui->constraint_direction_comboBox->currentText().toStdString();
        constraint_data.tag = ui->constraint_tag_lineEdit->text().toStdString();
        constraint_data.entity_environment_primitive_type = first_entity_widgets_.primitive_type->currentText().toStdString();
        constraint_data.entity_environment = get_entity_names_by_primitive_type(first_entity_widgets_);
        constraint_data.entity_robot_primitive_type = second_entity_widgets_.primitive_type->currentText().toStdString();
        constraint_data.entity_robot =get_entity_names_by_primitive_type(second_entity_widgets_);
        try{
        rce_.replace_data(constraint_tag.toStdString(), constraint_data);
         }
         catch(const std::exception& e){
            QMessageBox::critical(
                this,
                "Configuration Error",
                QString::fromStdString(e.what())
            );
        reload_data_inside(constraint_tag); 
        return;
        }
    }
    else if(ui->constraint_vfi_type_comboBox->currentText()== VFI_TYPES[1]) //ROBOT_TO_ROBOT
    {
        VFIConfigurationFile::ROBOT_TO_ROBOT_DATA_V3 constraint_data;
        constraint_data.vfi_type = ui->constraint_vfi_type_comboBox->currentText().toStdString();
        constraint_data.safe_distance = ui->constraint_safe_distance_doubleSpinBox->value();
        constraint_data.buffer = ui->constraint_buffer_doubleSpinBox->value();
        constraint_data.vfi_gain = ui->constraint_gain_doubleSpinBox->value();
        constraint_data.direction = ui->constraint_direction_comboBox->currentText().toStdString();
        constraint_data.tag = ui->constraint_tag_lineEdit->text().toStdString();
        constraint_data.entity_one_primitive_type = first_entity_widgets_.primitive_type->currentText().toStdString();
        constraint_data.entity_one = get_entity_names_by_primitive_type(first_entity_widgets_);
        constraint_data.entity_two_primitive_type = second_entity_widgets_.primitive_type->currentText().toStdString();
        constraint_data.entity_two = get_entity_names_by_primitive_type(second_entity_widgets_);
        try{
            rce_.replace_data(constraint_tag.toStdString(), constraint_data);
        }
        catch(const std::exception& e){
            QMessageBox::critical(
                this,
                "Configuration Error",
                QString::fromStdString(e.what())
            );
            reload_data_inside(constraint_tag); 
            return;
        }
    }
    reload_data_inside(ui->constraint_tag_lineEdit->text()); //Refreshes the config file and updates the GUI fields accordingly
    document_changed(); //Emit signal to notify that the document has changed
}
void ConstraintPanel::constraint_delete_button_clicked()
{
    //Triggered when user clicks the delete button for constraint
    QString constraint_tag = ui->constraint_comboBox->currentText();

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Delete Constraint",
        "Are you sure you want to delete the constraint '" + constraint_tag + "'?",
        QMessageBox::Yes | QMessageBox::No
    );
    if (reply == QMessageBox::Yes) {
    try{
        rce_.remove_data(constraint_tag.toStdString());
    }
    catch(const std::exception& e){
        QMessageBox::critical(
            this,
            "Configuration Error",
            QString::fromStdString(e.what())
        );
        
        return;
    }
    reload_data_inside(QString("Select a constraint")); //Refreshes the config file and updates the GUI fields accordingly
    document_changed(); //Emit signal to notify that the document has changed
    }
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
 * @brief ConstraintPanel::find_robot_entities_on_line returns a vector of robot entity names that are on the same line as the given robot entity.
 * @param robot_entity_line The robot entity to check
 * @return QStringList of robot entity names that are on the same line
 */
QStringList  ConstraintPanel::find_entities_on_line(const VFIConfigurationFile::ROBOT_ENTITY& entity_line)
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

void ConstraintPanel::init_constraint_panel()
{
    ui->constraint_info_GroupBox->setVisible(false);
    ui->constraint_enable_checkBox->setVisible(false);
    ui->constraint_enable_checkBox->setChecked(false);

    first_entity_widgets_.point_rows->setHidden(true);
    first_entity_widgets_.point_label->setHidden(true);

    second_entity_widgets_.point_rows->setHidden(true);
    second_entity_widgets_.point_label->setHidden(true);
}

void ConstraintPanel::fill_common_constraint_fields(const VFIConfigurationFile::DataV3& vfis)
{
    ui->constraint_info_GroupBox->setVisible(true);
    ui->constraint_enable_checkBox->setVisible(true);
    std::visit([&](const auto& arg) {
                ui->constraint_tag_lineEdit->setText(QString::fromStdString(arg.tag));
                ui->constraint_vfi_type_comboBox->setCurrentText(QString::fromStdString(arg.vfi_type));
                ui->constraint_gain_doubleSpinBox->setValue(arg.vfi_gain);
                ui->constraint_safe_distance_doubleSpinBox->setValue(arg.safe_distance);
                ui->constraint_buffer_doubleSpinBox->setValue(arg.buffer);
                ui->constraint_direction_comboBox->setCurrentText(QString::fromStdString(arg.direction));
        }, vfis);
}

void ConstraintPanel::fill_entity(const VFIConfigurationFile::ENVIRONMENT_TO_ROBOT_DATA_V3& v)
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

void ConstraintPanel::fill_entity(const VFIConfigurationFile::ROBOT_TO_ROBOT_DATA_V3& v)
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

void ConstraintPanel::fill_linesegment_extra_entities(const EntityDataWidgets& entity_widgets, const QStringList& entities_on_line, const QString& point1, const QString& point2)
{
    entity_widgets.point_rows->setHidden(false);
    entity_widgets.point_label->setHidden(false);
    gui_utils::set_combobox_items(entity_widgets.point1, entities_on_line, point1);
    gui_utils::set_combobox_items(entity_widgets.point2, entities_on_line, point2);
}

std::vector<std::string> ConstraintPanel::get_entity_names_by_primitive_type(const EntityDataWidgets& entity_widgets)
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
   




#ifndef INCLUDE_PHYSICS_PHYSICS_MODEL_CONSTRAINT_BODIES_ITERATOR_H
#define INCLUDE_PHYSICS_PHYSICS_MODEL_CONSTRAINT_BODIES_ITERATOR_H
#include "physics/physics_model_constraint_reference.h"
#include "physics/physics_model_constraint_types.h"
#include "physics/physics_model_definitions.h"
#include "physics/physics_model_constraint_definition.h"
struct s_physics_model_definition;
class c_physics_model_constraint_bodies_iterator
{
public:
    __forceinline c_physics_model_constraint_bodies_iterator(s_physics_model_definition *physics_model_definition)
        : m_physics_model_definition(physics_model_definition) { init(); }
    __forceinline s_physics_model_constraint_bodies *get()
    {
        return physics_model_constraint_reference_get_constraint_bodies(m_physics_model_definition, &m_constraint_reference);
    }
    __forceinline e_physics_model_constraint_type get_constraint_type() const { return (e_physics_model_constraint_type)m_constraint_reference.constraint_type; }
    __forceinline long get_constraint_type_index() const { return m_constraint_reference.constraint_type_index; }
    void next();
private:
    void init();
    s_physics_model_definition *m_physics_model_definition;
    s_physics_model_constraint_reference m_constraint_reference;
};
#endif

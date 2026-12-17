#include <Test.h>



ON_VALUES_ASSIGNED_IMPLEMENTATION(Test)
{
    m_script = LScript::Script_Stub::construct_from(m_script_stub);
    delete m_script_stub;
    m_script_stub = nullptr;

    m_script->set_context_object("Test", "test", this);
}


SCRIPTABLE_CLASS_BEGIN(Test)

INIT_SCRIPTABLE_CONST_FUNCTION(std::string, get_string_const)

SCRIPTABLE_CLASS_END;

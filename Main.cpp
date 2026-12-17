#include <iostream>

#include <Test.h>

#include <pybind11/embed.h>

#include <L_Script/Debug/Variable_Instance_Counter.h>
#include <Python_Script/Python_Script_Engine.h>


int main()
{
    srand(time(nullptr));

    L_CREATE_LOG_LEVEL(LScript::Variable_Instance_Counter::Log_Level);

    LV::Object_Constructor object_constructor;

    LScript::register_types(object_constructor);

    object_constructor.register_type<Test>();

    LV::MDL_Reader reader;
    reader.parse_file("../Resources/Test_Test");

    Test* test = (Test*)object_constructor.construct(reader.get_stub("Test_Test"));

    test->test();
    test->test();

    delete test;

    std::cout << "instances left: " << LScript::Variable_Instance_Counter::instance().counter() << std::endl;

    for(LScript::Variable_Instance_Counter::Pointers_Map::Const_Iterator it = LScript::Variable_Instance_Counter::instance().registered_variables().iterator(); !it.end_reached(); ++it)
    {
        std::cout << "Lost variable id: " << *it << std::endl;
    }

    return 0;
}

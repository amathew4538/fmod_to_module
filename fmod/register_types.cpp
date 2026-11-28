#include "register_types.h"
#include "core/config/engine.h"
#include "core/object/object.h"
#include "core/extension/gdextension_interface.gen.h"
#include "core/extension/gdextension_manager.h"
#include "./gdextension_static_library_loader.h"
#include "core/object/ref_counted.h"

extern "C" {
    GDExtensionBool fmod_library_init(
        GDExtensionInterfaceGetProcAddress p_get_proc_address,
        GDExtensionClassLibraryPtr p_library,
        GDExtensionInitialization *r_initialization
    );
}

void initialize_fmod_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SERVERS) {
		return;
	}
	if (Engine::get_singleton()->is_project_manager_hint()) {
        	return;
    	}

	Ref<GDExtensionStaticLibraryLoader> loader;
	loader.instantiate();
	loader->set_entry_funcptr((void*)&fmod_library_init);
	GDExtensionManager::get_singleton()->load_extension_with_loader("fmod", loader);
}

void uninitialize_fmod_module(ModuleInitializationLevel p_level) {
}

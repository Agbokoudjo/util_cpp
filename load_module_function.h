
/*
 * This file is part of the project by AGBOKOUDJO Franck.
 *
 * (c) AGBOKOUDJO Franck <internationaleswebservices@gmail.com>
 * Phone: +229 01 67 25 18 86
 * LinkedIn:
 * https://www.linkedin.com/in/internationales-web-apps-services-120520193/
 * Github: https://github.com/Agbokoudjo/
 * Company: INTERNATIONALES WEB APPS & SERVICES
 *
 * For more information, please feel free to contact the author.
 */

#include <dlfcn.h>
#include <string>
#include <stdexcept>

template <typename FuncType>
FuncType load_module_function(const std::string& libraryPath, const std::string& functionName) {
    void* handle = dlopen(libraryPath.c_str(), RTLD_LAZY);
    if (!handle) {
        throw std::runtime_error("Impossible de charger la bibliothèque: " + std::string(dlerror()));
    }

    void* funcPtr = dlsym(handle, functionName.c_str());
    if (!funcPtr) {
        dlclose(handle);
        throw std::runtime_error("Fonction non trouvée: " + std::string(dlerror()));
    }

    // Ne pas fermer la bibliothèque ici !
    return reinterpret_cast<FuncType>(funcPtr);
}

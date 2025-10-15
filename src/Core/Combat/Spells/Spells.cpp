#include "Spells.hpp"
#include <iostream>
#include <cassert>
#include <filesystem>
#include <functional>

static global::SpellContainer* instance = nullptr;

// t‰‰ looppaa kansiot ja etsii kyseiset tiedostot. Anna t‰lle callback func.
static void processFilesInDirectory(
    const std::string& directoryPath,
    const std::function<void(const std::filesystem::path&)>& processFileFunc,
    const std::string& fileExtension)
{
    try
    {
        if (!std::filesystem::exists(directoryPath) || !std::filesystem::is_directory(directoryPath))
        {
            std::cerr << "Error: The provided path is not a valid directory" << directoryPath << "\n";
            return;
        }

        for (const std::filesystem::directory_entry& entry : std::filesystem::recursive_directory_iterator(directoryPath))
        {
            if (entry.is_regular_file() && entry.path().extension() == fileExtension)
            {
                processFileFunc(entry.path());
            }
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error while processing the directory: " << e.what() << "\n";
    }
}


void global::SpellContainer::load()
{
	assert(!instance);
	instance = new SpellContainer();
}

void global::SpellContainer::shutDown()
{
	assert(instance);
	delete instance;
	instance = nullptr;
}

/*
	T‰‰ luodaan ohjelman alussa vaikka toisella threadill‰? emt
	Se lataa kaikki spellit. Sama menee myˆs vihollisille mutta
	 eri paikassa.
	 
	 Koska taisteluita tapahtuu usein. On parasta j‰tt‰‰ loitsut muistiin. Pelin
	  sammuesa voimme vapauttaa sen.
*/


// weeeee...
global::SpellContainer::SpellContainer()
{
}

global::SpellContainer::~SpellContainer()
{
}

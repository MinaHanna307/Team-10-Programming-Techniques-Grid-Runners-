#define MINIAUDIO_IMPLEMENTATION
#include "ApplicationManager.h"
#include "miniaudio.h"
#include <iostream>
// This Main Function Must NOT be Changed

int main()
{
	ma_engine engine;
	ma_sound  backmusic;
	if (ma_engine_init(nullptr, &engine) != MA_SUCCESS) {
		std::cout << "Audio Engine initialization failed"<<std::endl;
		return-1;
	}
	
	if (ma_sound_init_from_file(&engine, "Sound\\back.mp3", MA_SOUND_FLAG_STREAM, nullptr, nullptr, &backmusic) != MA_SUCCESS) {
		std::cout << "BackGround music initialization failed" << std::endl;
		return-1;

	}
	ma_sound_set_looping(&backmusic, MA_TRUE);
	ma_sound_start(&backmusic);
	
	ActionType ActType;

	//Create an object of ApplicationManager
	ApplicationManager AppManager;

	do
	{		
		//Read user action
		ActType = AppManager.GetUserAction();

		//Exexute the action
		AppManager.ExecuteAction(ActType);

		//Update the drawings of the window after executing the action
		AppManager.UpdateInterface();

	} while(ActType != EXIT);
	
	ma_sound_uninit(&backmusic);
	ma_engine_uninit(&engine);
	return 0;
}



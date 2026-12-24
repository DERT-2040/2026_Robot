// Local
#include "include/FMSInfo.h"

void FMSInfo::PreStepCallback()
{
	gameData = wpi::MatchState::GetGameData();
	Robot_Control_U.MatchTime = wpi::MatchState::GetMatchTime().value();

	if(gameData.has_value() && gameData->length() > 0) 
	{
		switch (gameData.value()[0])
		{
		case 'B' :
		Robot_Control_U.IsBlueInactiveFirst = 1; break;
		
		case 'R' :
		Robot_Control_U.IsBlueInactiveFirst = 0; break;
		
		default :
		//This is corrupt data
		break;
		}
	}
	else 
	{
		Robot_Control_U.IsBlueInactiveFirst = 0;
	}

	if(hasIntChanged(static_cast<int>(Robot_Control_U.GameState), previous))
	{
		if(wpi::MatchState::GetAlliance().has_value())
			switch(wpi::MatchState::GetAlliance().value())
			{
				case wpi::Alliance::RED:
					Robot_Control_U.IsBlueAlliance = 0; break;

				case wpi::Alliance::BLUE: 
					Robot_Control_U.IsBlueAlliance = 1; break;

				default:
					THROW_ERROR("Alliance value neither RED or BLUE");
			}
		else
			Robot_Control_U.IsBlueAlliance = 1;
		
		Odometry_U.IsBlueAlliance = Robot_Control_U.IsBlueAlliance;
	}
}

void FMSInfo::PostStepCallback() {}

bool FMSInfo::hasIntChanged(int current, int& previous)
{
	if(current == previous) return false;
	previous = current;
	return true;
}
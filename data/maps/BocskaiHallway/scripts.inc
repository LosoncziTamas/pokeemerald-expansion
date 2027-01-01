BocskaiHallway_MapScripts::
	.byte 0

BocskaiHallway_EventScript_SaveHanbao::
	lockall
	playmoncry SPECIES_GROWLITHE, CRY_MODE_ENCOUNTER
	msgbox BocskaiHallway_Text_Growling, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	givemon SPECIES_EEVEE, 5
	setflag FLAG_SYS_POKEMON_GET
	removeobject LOCALID_HALLWAY_HANBAO
	setwildbattle SPECIES_GROWLITHE, 5
	dowildbattle
	removeobject LOCALID_HALLWAY_GROWLITHE
	msgbox BocskaiHallway_Text_Safe, MSGBOX_DEFAULT
	releaseall
	end

BocskaiHallway_Text_Growling:
	.string "The neighbour's GROWLITHE has\n"
	.string "cornered Hanbao!\p"
	.string "Hanbao runs to your side!$"

BocskaiHallway_Text_Safe:
	.string "GROWLITHE ran home.\n"
	.string "Hanbao is safe with you!$"

BocskaiHallway_Movement_GrowlitheGoHome:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	face_down
	set_invisible
	step_end

BocskaiHallway_Movement_NeighbourGoHome:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	set_invisible
	step_end

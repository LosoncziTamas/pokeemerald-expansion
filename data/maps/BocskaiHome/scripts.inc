BocskaiHome_MapScripts::
	.byte 0

BocskaiHome_EventScript_Umbreon::
	lock
	faceplayer
	playmoncry SPECIES_UMBREON, CRY_MODE_NORMAL
	msgbox BocskaiHome_Text_Umbreon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

BocskaiHome_EventScript_Eevee::
	lock
	faceplayer
	playmoncry SPECIES_EEVEE, CRY_MODE_NORMAL
	msgbox BocskaiHome_Text_Eevee, MSGBOX_DEFAULT
	waitmoncry
	release
	end

BocskaiHome_Text_Umbreon:
	.string "Hi, I'm Kele!\n"
	.string "Prrrr.$"

BocskaiHome_Text_Eevee:
	.string "I'm Hanbao!\n"
	.string "...MEOW.$"

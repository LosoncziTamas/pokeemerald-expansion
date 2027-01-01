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

BocskaiHome_Text_Umbreon:
	.string "KELE: Prrrrr!$"

BocskaiHome_EventScript_XiaoTrigger::
	lockall
	playse SE_PIN
	applymovement LOCALID_HOME_XIAO, BocskaiHome_Movement_XiaoApproach
	waitmovement 0
	msgbox BocskaiHome_Text_XiaoHanbaoGone, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HOME_XIAO, BocskaiHome_Movement_XiaoReturn
	waitmovement 0
	setvar VAR_BOCSKAI_STORY, 1
	releaseall
	end

BocskaiHome_Movement_XiaoApproach:
	emote_exclamation_mark
	delay_16
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

BocskaiHome_Movement_XiaoReturn:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	face_left
	step_end

BocskaiHome_Text_XiaoHanbaoGone:
	.string "XIAO: Something terrible has\n"
	.string "happened!\p"
	.string "Hanbao has escaped, and I can't\n"
	.string "find him anywhere!\p"
	.string "Please find him and bring him\n"
	.string "back!$"

BocskaiHome_EventScript_Xiao::
	lock
	faceplayer
	goto_if_set FLAG_HIDE_HALLWAY_HANBAO, BocskaiHome_EventScript_XiaoThanks
	msgbox BocskaiHome_Text_Xiao, MSGBOX_DEFAULT
	release
	end

BocskaiHome_Text_Xiao:
	.string "XIAO: Please hurry,\n"
	.string "he can't have gone far!$"

BocskaiHome_EventScript_XiaoThanks::
	msgbox BocskaiHome_Text_XiaoThanks, MSGBOX_DEFAULT
	release
	end

BocskaiHome_Text_XiaoThanks:
	.string "XIAO: You're the best!\n"
	.string "Thanks for saving him!$"

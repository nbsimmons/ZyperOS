CHECKS += check-g350-board
#| G350 test build: PWM0 is the sole motor-pin owner, USB VBUS uses OTG_SWITCH, speaker
#| routing is SPK, controls match the tested adaptation, the boot selects the complete
#| G350 DTB without an R36S panel overlay, and released R36S defaults remain unchanged

check-g350-board:
	@python3 tools/g350-board-check.py

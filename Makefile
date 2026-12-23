
CC=       gcc
RM=       rm -f

CFLAGS=       -MMD -MP -std=c11 -Wall \
              -Wextra -Werror -Wconversion
LDFLAGS=

REL_CFLAGS=   -O2 -DNDEBUG
REL_LDFLAGS=  -O2

DBG_CFLAGS=   -Og -g -fsanitize=undefined -fno-sanitize-recover=all
DBG_LDFLAGS=  -Og -g -fsanitize=undefined -fno-sanitize-recover=all



SRC=  main.c util.c util_vgetopt.c
OBJ=  $(SRC:.c=.o)
DEP=  $(OBJ:.o=.d)
TRG=  vas


default: debug
release debug: $(TRG)

release: CFLAGS+=  $(REL_CFLAGS)
release: LDFLAGS+= $(REL_LDFLAGS)

debug:   CFLAGS+=  $(DBG_CFLAGS)
debug:   LDFLAGS+= $(DBG_LDFLAGS)


$(TRG): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

-include $(DEP)


.PHONY: clean help echo

clean:
	$(RM) $(OBJ) $(TRG) $(DEP)

help:
	@echo 'Targets:'
	@echo '  default     Set to: debug'
	@echo '  release     Dist build.'
	@echo '  debug       Development build.'
	@echo
	@echo '  clean       Remove generated files.'
	@echo '  help        Show this help.'
	@echo '  echo        Show make vars.'

echo:
	@echo 'CC=   $(CC)'
	@echo 'RM=   $(RM)'
	@echo
	@echo 'CFLAGS= $(CFLAGS)'
	@echo 'LDFLAGS= $(LDFLAGS)'
	@echo
	@echo 'REL_CFLAGS= $(REL_CFLAGS)'
	@echo 'REL_LDFLAGS= $(REL_LDFLAGS)'
	@echo
	@echo 'DBG_CFLAGS= $(DBG_CFLAGS)'
	@echo 'DBG_LDFLAGS= $(DBG_LDFLAGS)'

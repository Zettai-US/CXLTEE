obj-m += cxltee_mailbox.o
cxltee_mailbox-y := mailbox.o transport.o
KDIR ?= /lib/modules/$(shell uname -r)/build
.PHONY: all clean test
all:
	$(MAKE) -C $(KDIR) M=$(CURDIR) modules
clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) clean
test:
	python3 check_contract.py
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined -fno-omit-frame-pointer transport.c test_transport.c -o test_transport
	./test_transport

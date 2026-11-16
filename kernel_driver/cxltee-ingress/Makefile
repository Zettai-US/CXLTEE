obj-m += cxltee_ingress.o
cxltee_ingress-y := ingress.o
obj-m += cxltee_source.o
cxltee_source-y := source.o
KDIR ?= /lib/modules/$(shell uname -r)/build
.PHONY: all clean test
all:
	$(MAKE) -C $(KDIR) M=$(CURDIR) modules
clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) clean
test:
	$(CC) -std=c11 -Wall -Wextra -Werror -O1 -g -fsanitize=address,undefined test_bounds.c -o test_bounds
	./test_bounds
	$(CC) -std=c11 -Wall -Wextra -Werror -O1 -g -fsanitize=address,undefined test_source_bounds.c -o test_source_bounds
	./test_source_bounds

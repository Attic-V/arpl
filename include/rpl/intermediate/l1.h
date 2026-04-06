#ifndef rpl_L1_H
#define rpl_L1_H

struct l1_name {
	char *package;
	char **namespaces;
	int namespacec;
	char *identifier;
};

struct l1_declaration {
	struct l1_name *name;
};

struct l1_root {
	struct l1_declaration **declarations;
	int declarationc;
};

void l1_display(struct l1_root *l1);

#endif

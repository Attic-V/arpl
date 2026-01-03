#include "instruction.h"

#include <stdio.h>
#include <stdlib.h>

char *instruction_getTypeLabel (enum instruction_type type)
{
	switch (type) {
	case instruction_End: return "End";
	case instruction_Immediate: return "Immediate";
	case instruction_Ret: return "Ret";
	case instruction_Sum: return "Sum";
	case instruction_Difference: return "Difference";
	case instruction_Negation: return "Negation";
	case instruction_Product: return "Product";
	}

	abort();
}

void instruction_display (struct instruction_instruction instruction)
{
	switch (instruction.type) {
	case instruction_End:
		puts("end");
		return;
	case instruction_Immediate:
		printf("t%d = %d\n"
			, instruction.as.immediate.t0
			, instruction.as.immediate.value
			);
		return;
	case instruction_Ret:
		printf("ret t%d\n"
			, instruction.as.ret.t0
			);
		return;
	case instruction_Sum:
		printf("t%d = t%d + t%d\n"
			, instruction.as.sum.t0
			, instruction.as.sum.t1
			, instruction.as.sum.t2
			);
		return;
	case instruction_Difference:
		printf("t%d = t%d - t%d\n"
			, instruction.as.difference.t0
			, instruction.as.difference.t1
			, instruction.as.difference.t2
			);
		return;
	case instruction_Negation:
		printf("t%d = -t%d\n"
			, instruction.as.negation.t0
			, instruction.as.negation.t1
			);
		return;
	case instruction_Product:
		printf("t%d = t%d * t%d\n"
			, instruction.as.product.t0
			, instruction.as.product.t1
			, instruction.as.product.t2
			);
		return;
	}
}

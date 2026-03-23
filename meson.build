project('rpl', 'c', default_options: [ 'c_std=c99', 'werror=true' ])

executable(
	meson.project_name(),
	'src/ast.c',
	'src/data_type.c',
	'src/file.c',
	'src/hash.c',
	'src/ir.c',
	'src/ir_gen.c',
	'src/main.c',
	'src/memory.c',
	'src/parser.c',
	'src/semantic.c',
	'src/scanner.c',
	'src/scope.c',
	'src/symbol.c',
	'src/table.c',
	'src/x86_gen.c',
	include_directories: include_directories('include'),
	c_args: [ '-pedantic-errors' ],
	dependencies: [ dependency('arena') ],
)

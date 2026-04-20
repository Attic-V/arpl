project('rpl', 'c', default_options: [ 'c_std=c89', 'werror=true' ])

executable(
	meson.project_name(),
	'src/ast.c',
	'src/file.c',
	'src/main.c',
	'src/parser.c',
	'src/pass/build_symbol_table.c',
	'src/pass/verify_file_location.c',
	'src/path.c',
	'src/scanner.c',
	'src/symbol.c',
	'src/symbol_table.c',
	'src/vector_builder.c',
	include_directories: include_directories('include'),
	c_args: [ '-pedantic-errors' ],
	dependencies: [
		dependency('arena'),
		dependency('box'),
	],
)

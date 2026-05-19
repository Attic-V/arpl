project('rpl', 'c', default_options: [
	'c_std=c89',
	'werror=true',
	'optimization=2',
])

executable(
	meson.project_name(),
	'src/ast.c',
	'src/file.c',
	'src/hashtable.c',
	'src/main.c',
	'src/parser.c',
	'src/pass/build_symboltable.c',
	'src/pass/verify_file_location.c',
	'src/path.c',
	'src/scanner.c',
	'src/symboltable.c',
	'src/vector_builder.c',
	include_directories: include_directories('include'),
	c_args: [ '-pedantic-errors' ],
	dependencies: [
		dependency('arena'),
		dependency('box'),
	],
	install: true,
)

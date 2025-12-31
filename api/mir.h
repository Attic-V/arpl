#ifndef MIR_API_H
#define MIR_API_H

/**
 * \defgroup mir_api MIR API
 * \brief Middle Intermediate Representation
 */

/**
 * \brief MIR Instruction
 * \ingroup mir_api
 */
typedef struct mir_mir *mir_Mir;

/**
 * \brief Create a number instruction.
 * \ingroup mir_api
 *
 * \param value The value of the number instruction.
 * \return instruction.
 *
 * \note The instruction must be destroyed with `mir_destroy()`.
 */
mir_Mir mir_createNumber (int value);

/**
 * \brief Deep copy an instruction.
 * \ingroup mir_api
 *
 * \param mir The instruction.
 * \return A copy of the instruction.
 *
 * \note the instruction must be destroyed with `mir_destroy()`.
 */
mir_Mir mir_copy (mir_Mir mir);

/**
 * \brief Destroy an instruction.
 * \ingroup mir_api
 *
 * \param mir The instruction.
 */
void mir_destroy (mir_Mir mir);

/**
 * \brief Write a formatted instruction to stdout.
 * \ingroup mir_api
 *
 * The formatted output is the same format as from `mir_format()`.
 *
 * \param mir The instruction.
 */
void mir_display (mir_Mir mir);

/**
 * \brief Return a formatted instruction as a string.
 * \ingroup mir_api
 *
 * \param mir The instruction.
 * \return String representation of the instruction.
 *
 * \attention The string must be freed with `free()`.
 */
char *mir_format (mir_Mir mir);

/**
 * \brief Check if an instruction is a number.
 * \ingroup mir_api
 *
 * \param mir The instruction.
 * \return `true` if the instructon is a number, `false` otherwise.
 */
bool mir_isNumber (mir_Mir mir);

/**
 * \brief Get the value of a number instruction.
 * \ingroup mir_api
 *
 * \param mir The instruction.
 * \return The instruction number value.
 *
 * \warning Using this on a non number instruction will result in undefined
 * behavior. To avoid this, it is recommended that you first check the
 * instruction type with `mir_isNumber()`.
 */
int mir_getNumberValue (mir_Mir mir);

#endif

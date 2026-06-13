#include <string>
#include <list>
#include <vector>
#include <initializer_list>
#include <memory>
#include <cassert>
#include <optional>
#include <format>

namespace imgexc
{
	/// <summary>
	/// Parses command-line arguments and console input strings based on registered signatures.
	/// </summary>
	class CommandArgParser
	{
	protected:
		/// <summary>
		/// Configuration template defining the rules for a single expected argument.
		/// </summary>
		struct ArgTemplate
		{
			/// <summary>The unique identifier string (label) for the argument.</summary>
			std::string label_;
			/// <summary>The list of keys/flags associated with this argument (e.g., "-h", "--help").</summary>
			std::list<std::string> keys_;
			/// <summary>Indicates whether the argument includes a short single-character key.</summary>
			bool has_short_key_ = false;
			/// <summary>The number of expected parameters. A value of -1 indicates an unconstrained list.</summary>
			int param_amount_ = -2;
			/// <summary>Specifies whether the parameters for this argument are strictly required.</summary>
			bool is_param_required_ = false;
			/// <summary>A descriptive help text explaining the purpose of the argument.</summary>
			std::string description_;
		};
		/// <summary>
		/// A fluent builder class used to configure individual argument options.
		/// </summary>
		class ArgWrapper
		{
		public:
			/// <summary>Sets the unique label for the current argument.</summary>
			/// <param name="label">The string label acting as the argument identifier.</param>
			/// <returns>A reference to the current object for method chaining.</returns>
			ArgWrapper& Label(std::string label);
			/// <summary>Defines the keys/flags used to match this argument during parsing.</summary>
			/// <param name="key_list">An initializer list of string keys ({"-f", "--file"}) or ({}) for "zero-key" argument.</param>
			/// <returns>A reference to the current object for method chaining.</returns>
			ArgWrapper& Keys(std::initializer_list<std::string> key_list);
			/// <summary>Sets an empty list of keys, typically used for "zero-key" argument.</summary>
			/// <returns>A reference to the current object for method chaining.</returns>
			ArgWrapper& Keys();
			/// <summary>Configures the argument to strictly require its parameters.</summary>
			/// <returns>A reference to the current object for method chaining.</returns>
			ArgWrapper& ParamRequired();
			/// <summary>Configures the argument parameters as optional.</summary>
			/// <returns>A reference to the current object for method chaining.</returns>
			ArgWrapper& ParamOptional();
			/// <summary>Configures the argument as a standalone flag that accepts no parameters.</summary>
			/// <returns>A reference to the current object for method chaining.</returns>
			ArgWrapper& ParamNotExist();
			/// <summary>Sets the exact or maximum number of parameters allowed for the argument.</summary>
			/// <param name="amount">The parameter count. Pass -1 for unlimited parameters.</param>
			/// <returns>A reference to the current object for method chaining.</returns>
			ArgWrapper& ParamAmount(int amount);
			/// <summary>Adds a help description for the current argument.</summary>
			/// <param name="description">The text describing the argument's function.</param>
			/// <returns>A reference to the current object for method chaining.</returns>
			ArgWrapper& Description(std::string description);
			/// <summary>Finalizes the configuration of the current argument and saves it to the parser. Warning: multithread unsafe!</summary>
			/// <returns>A reference to the parent <see cref="CommandArgParser"/> to continue configuring other arguments.</returns>
			CommandArgParser& EndArg();
		private:
			ArgWrapper(CommandArgParser& parser);

			ArgTemplate template_;
			CommandArgParser& parent_parser_;

			bool called_ParamRequired_ParamOptional_{ false };
			bool called_ParamNotExist_ParamAmount_{ false };

			friend class CommandArgParser;
		};
		/// <summary>
		/// Contains the output, structural data, and status codes of a parsing operation.
		/// </summary>
		class Parsed
		{
		public:
			/// <summary>Checks whether an argument with the specified label was processed.</summary>
			/// <param name="label">The identifier label of the argument.</param>
			/// <returns>true if the argument was found in the input; otherwise, false.</returns>
			bool HasArg(const std::string& label);
			/// <summary>Retrieves the parsed parameters associated with the given argument label.</summary>
			/// <param name="label">The identifier label of the argument.</param>
			/// <returns>An <see cref="std::optional"/> containing the list of parameter strings if the argument exists.</returns>
			std::optional<std::list<std::string>> Arg(const std::string& label);
			/// <summary>Retrieves the labels of all arguments that were parsed.</summary>
			/// <returns>A vector of strings containing the successfully identified labels.</returns>
			std::vector<std::string> GetArgs();
			/// <summary>Checks whether the input was successful.</summary>
			/// <returns>true if the input was fully correct, false on syntax or validation errors.</returns>
			bool IsCorrect();
			/// <summary>
			/// Gets the structural evaluation code of the parsing operation.
			/// </summary>
			/// <returns>
			/// Status codes:
			/// <para>0 — Parsing successfully completed;</para>
			/// <para>1 — Error: Missing space after a closing quote;</para>
			/// <para>2 — Error: Expected a closing quote;</para>
			/// <para>3 — Error: Unknown key/flag encountered;</para>
			/// <para>4 — Error: Insufficient parameters provided for the key;</para>
			/// <para>5 — Error: Key is configured to accept no parameters;</para>
			/// <para>6 — Error: Unexpected parameter encountered;</para>
			/// <para>7 — Error: Parameter ambiguity (multiple matching target keys);</para>
			/// <para>8 — Error: Key duplication found in the input string.</para>
			/// </returns>
			int StatusCode();
			/// <summary>Returns current status or error token.</summary>
			/// <returns>A string message representing the parsing result.</returns>
			std::string StatusMessage();
		protected:
			int status_code_ = 0;
			std::string status_message_;
			std::vector<std::list<std::string>> args_;

			friend CommandArgParser;
		};
	protected:
		/// <summary>Splits a raw input string into separate lexer tokens, handling quoted sections.</summary>
		/// <param name="raw">The raw input view to tokenize.</param>
		/// <param name="tokens_out">The output list where valid tokens are appended.</param>
		/// <param name="parsed">The output state object used to report initial tokenization errors.</param>
		/// <returns>true if tokenization succeeded without syntax faults; otherwise, false.</returns>
		bool Tokenize(std::string_view raw, std::list<std::string>& tokens_out, Parsed& parsed);
		/// <summary>Internal implementation that validates and maps extracted tokens against configured argument templates.</summary>
		/// <param name="tokens_in">The input list of tokenized arguments.</param>
		/// <param name="parsed">The structural object populated with results and error validation data.</param>
		/// <returns>true if the tokens match the expected syntax rules; otherwise, false.</returns>
		bool ParseImpl(const std::list<std::string>& tokens_in, Parsed& parsed);
	private:
		std::vector<ArgTemplate> arg_signatures_;
		std::string description_;
	public:
		/// <summary>Starts the registration process for a new argument configuration.</summary>
		/// <returns>An <see cref="ArgWrapper"/> instance used to build the argument via chaining method.</returns>
		ArgWrapper BeginArg()&;
		/// <summary>Parses a single consolidated input string, such as a custom runtime console prompt command.</summary>
		/// <param name="input">The complete raw string containing commands, keys, and values.</param>
		/// <returns>A <see cref="Parsed"/> result container carrying parameters and status information.</returns>
		Parsed Parse(std::string input)&;
		/// <summary>Parses native command-line parameters directly from the application's entry entry point (main).</summary>
		/// <param name="argc">The argument count matching the system parameter.</param>
		/// <param name="argv">The array of null-terminated C-strings representing execution parameters.</param>
		/// <returns>A <see cref="Parsed"/> result container carrying parameters and status information.</returns>
		Parsed Parse(int argc, char** argv)&;
		/// <summary>Generates a formatted key manual string based on configured argument rules.</summary>
		/// <returns>A clean text layout detailing flags and argument context descriptions.</returns>
		std::string GetArgsDescription()&;
	};
}
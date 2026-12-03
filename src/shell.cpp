// Include for ALL definitions that are NOT inside the int main() context.
// The reason this exist? to shut up the warning about #pragma once.
#include "shell.hpp"
#include "include/std_glbl.hpp"
#include <algorithm>
#include <csignal>
#include <string>
namespace ARES {
  namespace IO {
    void clearTerminalContents(const std::vector<std::string>& args){
      printf ("\033[2J\033[3J\033[H");
    }
  }
}
// Normal Standalone workings, this affects only if you are building ARES as a WMF Module for LDSTS' Window Markup Format.
#ifndef __SELF_LIBARES
// ovbious main entry point. we might or might not need this... just saying, i
// is very self-explanatory.
int main(int argc, char *argv[]) {
  /*
    Use std::signal to ignore SIGINT(CTRL+C), used to keep the shell running even if user tries to terminate a RUNNING PROGRAM using CTRL+C.
    STD:SIGNAL is documented at: https://en.cppreference.com/c/program/signal (Dunno if this is the best reference, but, it works.)
  */
  std::signal(SIGINT, SIG_IGN); // Ignore Ctrl+C to prevent accidental termination of the shell.
  /*
   Initialize all internal variables, environment, and GEPs...
   this used to run depending on the casecall, but, Shell Modifiers shouldn't really affect, we want these to be loaded regardless.
   */
  ARES::CORE::init_system();

  /*
     Some Shell Modifiers checking on start up, so we know if we need to do something differently than the default AIM(Always Interactive Mode) casecall.
     Not explicitly necessary for ARES, but, i thought it would be nice to have.
     Notes? Yes, i didn't made this a MemMap, because the modifiers will NOT expand more than NI-Mode, and QUIET.
     These are just flag-checking. if we had more complex modifiers, ARES would fail on its purpose. which is to be simple and easy on memory.
     Which heavy MemMaps are not.
  */
  if (argc >= 3 && std::string(argv[1]) == "\\C") {
        std::string cmd = argv[2];

        auto tokens = ARES::MODULES::AEX::smart_tokenize(cmd);
        ARES::RTE::ENV::expand_variables(tokens);

        if (ARES::CORE::commands.count(tokens[0])) {
            ARES::CORE::commands[tokens[0]](tokens);
        } else if (tokens[0][0] == '@') {
            ARES::RTE::EXTERNALS::run_external(tokens[0].substr(1),
                         {tokens.begin() + 1, tokens.end()});
        } else {
            ARES::CORE::handle_syntax_punishment();
        }

        return last_error_code;
    }

  // Deadbrain simple checking for the quiet flag.
  if (
       (argc > 1 && (std::string(argv[1]) == "\\QUIET"              // Check for the `\QUIET` flag.
    || std::string(argv[1]) == "-q"))                               // Check for its UNIX equivalent `-q` flag.
    || fs::exists(ARES::RTE::ENV::internal_vars["HOME"]+"/.QUIET")  // Permanent quieting.
  ) {
    // I compressed this into a single line... because i disliked the code clutter of 100 if checks for the same shit.
    // Now it all checks for either flags, or the file in a single if check, if any of those return true, we skip the help message, which is a bit of the point of
    // the quiet flag anyways.
  }
  /// Oh, and this is the actual execution of the help message.  super duper complex process of putting a string out into the console.
  // I know, I know, super duper complex.
  else {
    std::cout << ARES::CORE::HELP::HLPMSG << std::endl;
  }
  std::string line;
  // These are... a bit for AEX, AEX defines these again(i believe), but. i am paranoid.
  bool condition_active = false; // are we inside an #IF block?
  bool condition_met = false;    // did the condition pass?

  // This is me being nice. and yes, it is hardcoded.
  // You get ONE way to personalize your environment before i drop you into the Interactive Prompt.
  // I know this is flaky. but, you shouldn't really worry about this, since all this does is run an init script if it exists. and is AEX, so, properly documented stuff.
  if (fs::exists(ARES::RTE::ENV::internal_vars["HOME"]+"/System/Programs/ARES/preinit.ares")){
    std::cout << "Running Pre-Init Automatization/Environment Setup" << std::endl ; // : " << ARES::RTE::ENV::internal_vars["HOME"]+"/System/Programs/ARES/preinit.ares" <<std::endl; // debug extras. not needed on normal execution.
    auto cli = "\\@AEX " + ARES::RTE::ENV::internal_vars["HOME"]+"/System/Programs/ARES/preinit.ares";
    auto tokens = ARES::MODULES::AEX::smart_tokenize(cli);
    if (ARES::CORE::commands.count(tokens[0])) {
      ARES::CORE::commands[tokens[0]](tokens);
    }
  }
  const fs::path default_prompt_file = fs::path(ARES::RTE::ENV::internal_vars["HOME"]) / "System/Programs/ARES/prompt";
  while (true) {
    std::string prompt = "ARES &> "; // default prompt, if no prompt file is found.
    // printf("Checking for prompt file at: %s\n", default_prompt_file.string().c_str());
    if (fs::exists(default_prompt_file)) {
      std::ifstream prompt_file(default_prompt_file);
      if (prompt_file.is_open()) {
        std::getline(prompt_file, prompt);
        prompt_file.close();
      }
    }
    std::cout << prompt;  // The prompt you see in the shell, this is hardcoded for now, but, yes, i am thinking about making it customizable in the future by using PlainASCIIStrings.
                              // No, we are not getting ANSI ECS in the prompt. that is NOT going to be a thing.

    // Redundant parsing :v
    if (!std::getline(std::cin, line))
      break;
    if (line.empty())
      continue;
    // Yes, there's command history, but is only stored in memory, and is not saved to disk. i was going to add a command to save it... but... why?
    push_history(line); // You know what you execute. you can just scroll up on the scrollback to see it. if you can't... work on your memory, bruh.

    // More redundant parsing... but, now this actually detects operands.
    auto tokens = ARES::MODULES::AEX::smart_tokenize(line);
    std::string cmd = tokens[0];

    // --- #IF / #ELSE BLOCK ---
    if (cmd == "\\#IF") {
      condition_active = true;
      if (line.find("RETURNS !0") != std::string::npos)
        condition_met = (last_error_code != 0);
      else
        condition_met = (last_error_code == 0);
      continue;
    }
    if (cmd == "\\#ELSE") {
      condition_met = !condition_met;
      continue;
    }
    if (cmd == "\\#ENDIF") {
      condition_active = false;
      condition_met = false;
      continue;
    }
    if (condition_active && !condition_met)
      continue; // skip line

    // --- VARIABLE ASSIGNMENT ---
    // Brief explanation?
    /**
     * If we have 2 tokens, but we lack \ or @, then we are going to assign a variable.
     * this is on PURPOSE to punish POSIX Users who are used to not namespacing their execution operands.
     * Not a bug, yes, this is supposed to be like this.
     *
     * If you want to run anything, you MUST use prefixes, and use the correct syntax. this is the WHOLE POINT of ARES.
     */
    if (tokens.size() == 2 && cmd[0] != '\\' && cmd[0] != '@') {
      ARES::RTE::ENV::internal_vars[cmd] = tokens[1];
      continue;
    }
    // Since i am nice, i expand all %VAR automatically. yes, this means you can use vars in your cli without weird bugs.
    // You're welcome.
    ARES::RTE::ENV::expand_variables(tokens);

    // Even more redundant parsing.
    // But we actually execute shit now.
    if (ARES::CORE::commands.count(tokens[0])) {
      ARES::CORE::commands[tokens[0]](tokens);
    } else if (tokens[0][0] == '@') {
      ARES::RTE::EXTERNALS::run_external(tokens[0].substr(1), {tokens.begin() + 1, tokens.end()});
    } else {
      ARES::CORE::handle_syntax_punishment();
    }
  }
  return 0;
}
#endif

#ifdef __SELF_LIBARES
#include <vector>
namespace WMF::Module::AEX {
  using namespace ARES::MODULES;
  void *executeAEXInline(
    std::stringstream *wmfConvertedFile /*
      Takes a stream of data for parsing, this so we can execute AEX instructions in Window Markup Format as a Interaction Format alongside
      WMF Visual Scripting.
    */
    ) {
    // Initialize the environment variables required by AEX.
    ARES::CORE::init_system();

    // Still in the works. DO NOT compile against libares, as libares is not yet a working library.
    // Placeholder for future implementation of AEX inside WMF.

  }

  // Same as above, but takes a file path instead.
  void *executeAEXInline(
    fs::path pathToFile /*
      Takes a file for parsing. AEX takes a file anyways, so we skip the whole complex InLine Parsing.
    */
    ) {
    ARES::CORE::init_system();

    // Compose the arguments for AEX. AEX needs a file path anyways, so, all we do is pass the path as is.
    std::vector<std::string> args;
    args.push_back((std::string)pathToFile);
    ARES::MODULES::AEX::execute_Ares_Automation(args);
  }

}
#endif

// for FS stuff.
#include "std_glbl.hpp"
#include <sstream>
#include <iomanip>
#include <iostream>
#include <filesystem>
#include <iomanip> // For pretty alignment
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace ARES
{
    namespace IO
    {
    namespace FileOperations
    {

      /*
        HVNK Path Translation Logic(In case you wanna use namespaced HVNK Paths instead of standard UNIX paths.)
        HVNK Path Format: <ns>:\\<path>\<to>\<file>
        Example:
          VFS:\\usr\local\bin\binary

        Example of HVNK Native Files:
          USER:\\Documents\MyDoc\
                .\type [Content: mime/type]
                .\encoding [Content: encoding type(UTF-8, UTF-16, etc.)]
                .\language [Content: language code(ISO 639-1/ISO 639-2/UTF-8.jp_JP, etc.)]
                .\content [Content: "Actual file content"]
                .\metadata [Content: field=value\nfield2=value2\n...]
                .\owner [Content: username]
                .\world_permissions [Content: user:group=<permission value>\nuser2:group2=<permission value>\n...]
      */
      #ifdef __OP_HVNK_NS
      // MARK: - Translate HVNK Paths to UNIX Paths.
      void hvnk2unix(std::filesystem::path &hvnk_ns_path){
        // Work in progress.
        // Placeholder for future implementation of a HVNK 2 UNIX Path Translation function.
      }
      #endif

      // MARK: - Create File/Directory Logic
      // Logic for @CREATE
      void handle_create(const std::vector<std::string> &args)
      {
        if (args.size() < 3)
          return;
        // @CREATE FILE <Path> [WITH <Contents>]
        if (args[1] == "FILE") {
          std::ofstream file(args[2]);
          if (args.size() >= 5 && args[3] == "WITH") {
            file << args[4];
          }
          return;
        }

        // @CREATE DIR <Path>
        if (args[1] == "DIR" && args.size() == 3) {
          try {
            fs::create_directory(args[2]);
          } catch (fs::filesystem_error e) {
            std::string emsg= "[\\@CREATE DIR \\ E] [" + std::string(e.what()) + "]";
            session_errors.push_back(emsg);
          }
          return;
        }

        // @CREATE DIR STRUCTURE <Path>
        if (args[1] == "DIR" && args[2] == "STRUCTURE" && args.size() >= 4) {
          try {fs::create_directories(args[3]);}
          catch (fs::filesystem_error e) {
            std::string emsg= "[\\@CREATE DIR STRUCTURE \\ E] [" + std::string(e.what()) + "]";
            session_errors.push_back(emsg);
          }
          return;
        }
      }

      // MARK: - Delete File/Directory Logic
      // Logic for @DELETE FILE <Path> | @DELETE DIR <Path> | @DELETE DIR RECURSIVELY
      // <Path>
      void handle_delete(const std::vector<std::string> &args)
      {
        if (args.size() < 3) {
          session_errors.push_back(
              "[DELETE]:[Syntax Error]:[Missing TYPE and PATH Sub-Operators]");
          return;
        }

        std::string type = args[1];

        // Case: @DELETE FILE <Path>
        if (type == "FILE") {
          if (!fs::exists(args[2])) {
            std::cerr << "[40433]:[FILE_NOT_FOUND] " << args[2] << std::endl;
            return;
          }
          fs::remove(args[2]);
          return;

        // Case: @DELETE DIR <Path> or @DELETE DIR RECURSIVELY <Path>
        if (type == "DIR") {
          // Subcase: RECURSIVELY
          if (args[2] == "RECURSIVELY" && args.size() >= 4) {
            fs::remove_all(args[3]);
            return;
          }
          // Standard DIR delete (must be empty)
          fs::remove(args[2]);
          return;
        }
      }
      }
    // NS:: IO::FileOperations::*
  static bool path_exists(const std::string &path)
  {
    std::ifstream f(path);
    //std::cout << "[DEBUG path_exists] '" << path << "' = " << f.good()
    //          << std::endl;
    return f.good();
  }

  // MARK: - Change Directory Logic
  // Logic for \\@CWD <path>
  void handle_cwd(const std::vector<std::string> &args)
  {
    // Syntax Check
    if (args.size() < 2) {
      session_errors.push_back(
          "[CWD] : [Syntax Error]:[Missing PATH Sub-Operator]");
      ARES::CORE::HELP::handle_help({"", "\\@CWD"});
      *global_err_ptr += 1;
      return;
    }

    fs::path new_path = args[1];
  
    // Validation using C++17 Filesystem
    if (!fs::exists(new_path)) {
      std::cerr << "[4083]:[PATH_NOT_FOUND] " << args[1] << std::endl;
      session_errors.push_back("[CWD]:[No Such Entry]:[\"" + args[1] + "\"]");
      *global_err_ptr += 1;
      return;
    }

    if (!fs::is_directory(new_path)) {
      std::cerr << "[4043]:[NOT_A_DIRECTORY] " << args[1] << std::endl;
      session_errors.push_back("[CWD]:[FILE ENTRY]:[\"" + args[1] + "\"]");
      *global_err_ptr += 1;
      return;
    }

    // Perform the move
    try {
      fs::current_path(new_path);
    } catch (const fs::filesystem_error &e) {
      std::cerr << "[4053]:[ACCESS_DENIED]" << std::endl;
      session_errors.push_back(
          "[CWD]:[SECINT]:[SystemMessage:" + std::string(e.what()) + "]");
      *global_err_ptr += 1;
    }
  }

    /**
     * @brief Logic for \@LDC [Path][\HIDDEN]. Lists the contents of a directory, optionally showing hidden files.
     * @param args A vector of strings containing the command arguments.
     *             args[0] is the command itself, args[1] is the optional
     *             directory path(or "\HIDDEN" flag), and args[2] can be "\HIDDEN" flag.
     *             If no path is provided, the current working directory is used.
     *             If "\HIDDEN" is provided, hidden files (those starting with a dot) will be included in the listing.
     * @warning Ensure that the provided path exists and is a directory. If the path does not exist, an error message will be printed and the session error log will be updated.
     */
    void handle_ldc(const std::vector<std::string> &args)
    {
      bool show_hidden = false;
      // Explicitly cast args[1] to fs::path to resolve compiler ambiguity
      fs::path target_path =
          (
            args.size() > 1 // Check if we have a second argument
            && args[1] != "\\HIDDEN" // Ensure we don't treat \HIDDEN as a path when we have a second argument.
          ) ? fs::path(args[1]) : fs::current_path(); // Set the target path to the provided argument or current working directory if none is provided.
        // If we have a second/third argument and it's "\HIDDEN", set show_hidden to true
        if (args.size() > 2 && // If args are bigger than 2.
        (   args[1] == "\\HIDDEN" // Check if the second argument is \HIDDEN
         || args[2] == "\\HIDDEN" // Or if the third argument is \HIDDEN
        )
        ) {
          show_hidden = true; // And flip the bit. This simply tells the program to show hidden files in the listing.
        }
      if (!fs::exists(target_path)) {
        std::cerr << "[4043]:[PATH_NOT_FOUND] " << target_path << std::endl;
        session_errors.push_back("[LDC]: [Target entry does NOT exist]");
        return;
      }

      std::cout << "[LISTING]: " << fs::absolute(target_path) << "\n";
      std::cout << "------------------------------------------\n";
    for (const auto &entry : fs::directory_iterator(target_path)) {
      try {
        // Tiny check for dotfiles/hidden files. Anything starting with a DOT is a hidden file in UNIX Systems(HVNK is a bit different thanks to HKINS, but this is for now only on UNIX.)
          if (
            !show_hidden /* Check the boolean flag(false check) */ && entry.path().filename().string()[0] == '.' // Compare the first character of the filename to a DOT(.) character.
          ) {
            // If it is a (.)DOT file/dir. Skip it, we don't wanna show it.
            continue; // Skip hidden files if not showing them
          }

          // Otherwise, print the entry with type and size information normally.
          std::string type_label = entry.is_directory() ? "[D] " : "[F] ";
          std::string size_info = "<DIR>";

          // ONLY call file_size if it is NOT a directory
          if (!entry.is_directory()) {
            const long long KB = 1024;
            const long long MB = KB * 1024;
            const long long GB = MB * 1024;
            const long long TB = GB * 1024;

            std::string size_measure = " B";
            double final_size = static_cast<double>(entry.file_size());

            if (entry.file_size() >= TB) {
              final_size /= TB;
              size_measure = " TB";
            } else if (entry.file_size() >= GB) {
              final_size /= GB;
              size_measure = " GB";
            } else if (entry.file_size() >= MB) {
              final_size /= MB;
              size_measure = " MB";
            } else if (entry.file_size() >= KB) {
              final_size /= KB;
              size_measure = " KB";
            }

            // Clean string formatting
            std::stringstream ss;
            ss << std::fixed << std::setprecision(2) << final_size << size_measure;
            size_info = ss.str();
          }

          std::cout << type_label << std::left << std::setw(20)
                    << entry.path().filename().string() << " | " << size_info
                    << "\n";
      } catch (const std::exception &e) {
        session_errors.push_back("[LDC]:[Could Not Read Entry]:[SystemMessage:" +
                                 std::string(e.what()) + "]");
      }
    }

      std::cout << "------------------------------------------" << std::endl;
    }
  }

  /**
   * @brief Logic for \@PCD. Prints the current working directory.
   * @param args A vector of strings containing the command arguments.
   *             args[0] is the command itself. No additional arguments are required for this command, but CLANG++ complains if you don't use the parameter... so we just have a unused var.
   */
  void handle_pcd(const std::vector<std::string> &args){
    auto unused = args[0]; // Unused parameter, just to avoid compiler warnings.
    auto current_path = fs::current_path().string(); // Get the current working directory using std::filesystem
    // VERY rare edge case where the current working directory might be NULL or empty. This can happen if the directory was deleted while the program was still running, or if the program was started in a non-existent directory.
    if (current_path.empty()) {
      std::cerr << "[4043]:[PATH_NOT_FOUND] Current working directory is empty." << "\r\0\n";
      session_errors.push_back("[PCD]:[Current Working Directory Not Found or Empty (Possibly Deleted while Still In Use, use \\@CWD to change to a valid directory)]");
    } else {
      std::cout << "Current Working Directory: " << current_path << "\r\0\n" << std::endl;
    }
  }
}
}
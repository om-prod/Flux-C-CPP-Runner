#include <iostream>
#include <vector>

// keep in mind these features:
// -gc={-options,}  set flags for C compiler (gcc), separated with a comma
// -gp={-options,}  set flags for C++ compiler (g++), separated with a comma

// TODO: -D if file is set to not be deleted, this flag 
// allows for a redirection of the executable's location.
// flux -d .../path

void usage_message() {
	std::cout << "usage:   flux [-options/flags] <c/c++ file> [arguments]\n"
			  << "example: \"flux tree.cpp 10\" or \"flux -s tictactoe.c\"\n"
	          << "flags: \n"
	          << "    -h               prompts this message; is ignored if not called first.\n"
	          << "                     (usage: flux -H)\n"
	          << "    -nh              don't add (./) to beginning of executable name to hide.\n"
	          << "    -nd              don't automatically delete executable.\n";	

	exit(0);
}

std::string create_compile_string(bool hidden, std::string fname_s, std::string fname, std::string compiler);
void        execute(bool do_delete, bool hidden, std::string compile_string, std::string fname_s),
            error_message(std::string err_msg, int arg_count);

int main(int argc, char* argv[]) {
	if(argc <= 1)
		error_message("absolute emptiness", -1);

	std::vector<std::string> arguments;
	
	bool        delete_always = true;
	bool        hide_file_always = true;
	bool		file_detected = false;
	std::string first_arg(argv[1]);
	std::string file_name_stripped;
	std::string file_name;
	std::string file_type;

	if(first_arg == "-h" || first_arg == "--help") 
		usage_message();

	for(size_t i = 1; i < argc; i++){
 		std::string elem(argv[i]);

 		if(elem.at(0) == '-' && !file_detected){
 			if(elem.size() == 1)
 				error_message("no preceding flag detected", i);

 			if(elem == "-nd"){
 				delete_always = false;
 				continue;
 			}
 			else if(elem == "-nh"){
 				hide_file_always = false;
 				continue;
 			}
 			else{
 				std::string err_msg = "unknown flag detected: " + elem;
 				error_message(err_msg, i);
 			}
 		}
 		else{
 			if(!file_detected){
 				size_t last_dot_index = elem.rfind('.');
 				size_t last_forwardslash = elem.find_last_of('/');
	
 				if(last_dot_index > elem.size()){
 					std::string err_msg = "file has no extension or flag has no prefix '-' : " + elem;
 					error_message(err_msg, i);
 				}
 				else if(last_dot_index+1 == elem.size()){
 					error_message("missing extension", i);
 				}
 				else if(last_forwardslash+1 == elem.size()){
 					error_message("invalid file, executable ends with '/'", i);
 				}

 				file_name = elem;
 				file_name_stripped = elem.substr(last_forwardslash+1, last_dot_index);
 				file_type = elem.substr(last_dot_index+1, elem.size()-1);
 				file_detected = true;
 			}
 			else{
 				arguments.push_back(elem);
 			}
 		}
	}

	if(file_type == "cpp" || file_type == "cxx" || file_type == "cc" || file_type == "c++"){
		std::string gpp_string = create_compile_string(hide_file_always, file_name_stripped, file_name, "g++");

		if(arguments.size() > 0){
			for(std::string arg : arguments){
				gpp_string.append(" " + arg);
			}
			execute(delete_always, hide_file_always, gpp_string, file_name_stripped);
		}
		else{
			execute(delete_always, hide_file_always, gpp_string, file_name_stripped);
		}
	}
	else if(file_type == "c"){
		std::string gcc_string = create_compile_string(hide_file_always, file_name_stripped, file_name, "gcc");

		if(arguments.size() > 0){
			for(std::string arg : arguments){
				gcc_string.append(" " + arg);
			}
			execute(delete_always, hide_file_always, gcc_string, file_name_stripped);
		}
		else{
			execute(delete_always, hide_file_always, gcc_string, file_name_stripped);
		}
	}
	else{
		std::cerr << "error: unknown file type detected: " << file_type << std::endl;
		usage_message();
	}

	return 0;
}

std::string create_compile_string(bool hidden, std::string fname_s, std::string fname, std::string compiler){
	std::string temp;
	if(hidden){
		temp = compiler + " -o ." + fname_s + " " + fname + " && " + "./." + fname_s;
	}
	else{
		temp = compiler + " -o " + fname_s + " " + fname + " && " + "./" + fname_s; 
	}
	return temp;
}

void execute(bool do_delete, bool hidden, std::string compile_string, std::string fname_s){
	// TODO: "std::vector<std::string> stack;"

	if(do_delete){
		std::string delete_string; 
		
		if(hidden){
			delete_string = "rm ." + fname_s;
		}
		else{
			delete_string = "rm " + fname_s;
		}

		system(compile_string.c_str());
		system(delete_string.c_str());
	}
	else{
		system(compile_string.c_str());
	}
}

void error_message(std::string err_msg, int arg_count){	
	if(arg_count >= 0){
		std::cerr << "error on arg (" << arg_count << "): " <<  err_msg << std::endl;
		usage_message();	
	}
	else{
		std::cerr << "error: " <<  err_msg << std::endl;
		usage_message();	
	}
}
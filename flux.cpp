#include <iostream>
#include <vector>

// keep in mind these features:
// -gc={-options,}  set flags for C compiler (gcc), separated with a comma
// -gp={-options,}  set flags for C++ compiler (g++), separated with a comma

void usage_message() {
	std::cout << "usage:   flux [-options/flags] <c/c++ file> [arguments]\n"
			  << "example: \"flux tree.cpp 10\" or \"flux -s tictactoe.c\"\n"
	          << "flags: \n"
	          << "    -h               prompts this message; is ignored if not called first.\n"
	          << "                     (usage: flux -h)\n"
	          << "    -nh               don't add (./) to beginning of executable name to hide.\n"
	          << "    -nd               don't automatically delete executable.\n";	

	exit(0);
}

std::string create_compile_string(bool hidden, std::string fname_s, std::string fname, std::string compiler);
void        execute(bool do_delete, bool hidden, std::string compile_string, std::string fname_s);

int main(int argc, char* argv[]) {
	if(argc <= 1) {
		std::cerr << "error: no flags nor file detected\n";
		usage_message();
	}

	std::vector<std::string> arguments;
	
	bool        delete_always = true;
	bool        hide_file_always = true;
	bool		file_detected = false;
	std::string first_arg(argv[1]);
	std::string file_name_stripped;
	std::string file_name;
	std::string file_type;

	if(first_arg == "-h") 
		usage_message();

	for(size_t i = 1; i < argc; i++){
 		std::string elem(argv[i]);

 		if(elem.at(0) == '-' && !file_detected){
 			if(elem.size() == 1){
				std::cerr << "error: no preceding flag detected\n";
 				usage_message();
 			}

 			if(elem == "-nd"){
 				delete_always = false;
 				continue;
 			}

 			if(elem == "-nh"){
 				hide_file_always = false;
 				continue;
 			}
 		}
 		else{
 			if(!file_detected){
 				size_t last_dot_index = (size_t) elem.rfind('.');
	
 				if(last_dot_index > elem.size()){
 					std::cerr << "error: file has no extension\n";
 					usage_message();
 				}
 				else if(last_dot_index+1 == elem.size()){
 					std::cerr << "error: missing extension\n";
 					usage_message();
 				}

 				file_name = elem;
 				file_name_stripped = elem.substr(0, last_dot_index);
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
#include <iostream>
#include <vector>
#include <map>

#define SIGINT 2
#define COMPILER_ERR 256

// keep in mind these features:
// -gc={-options,}  set flags for C compiler (gcc), separated with a comma
// -gp={-options,}  set flags for C++ compiler (g++), separated with a comma

std::vector<std::string> arguments;

// FLAGS
bool        delete_always    = true;
bool        hide_file_always = true;
bool		file_detected    = false;
bool        redirect_file    = false;
bool		view_stack       = false;
bool        new_max_given    = false;
// Metadata -- Data
std::string new_file_location; 
std::string file_name_stripped;
std::string file_name;
std::string file_type;
size_t      new_max_printable;

void usage_message(bool exit_with_error) {
	std::cout << "usage:   flux [-options/flags] <c/c++ file> [arguments]\n"
			  << "example: \"flux tree.cpp 10\" or \"flux -s tictactoe.c\"\n"
	          << "flags: \n"
	          << "    -h               prompts this message; is ignored if not called first.\n"
	          << "                     (usage: flux -H)\n"
	          << "    -nh              don't add (./) to beginning of executable name to hide.\n"
	          << "    -nd              don't automatically delete executable.\n"
	          << "    -d <path>        redirect executable's location.\n"
	          << "                     (warning: path is not checked. Be cautious. Will exit if \"mv\" command fails)\n"
	          << "    -vs              prints the command stack.\n"
	          << "    -as <number>     sets max argument printable to be what great number is given\n"
	          << "                     (default max: 5)\n"
	          << std::endl;	
	
	if(exit_with_error)
		exit(1);

	exit(0);
}

std::string create_compile_string (std::string compiler);
void        execute               (std::string compile_string),
            error_message         (std::string err_msg, int arg_count),
            evaluate_args         (char* values[], int count),
            view_cmd_stack        (const std::map<std::string, std::string> stack),
            differentiator        ();

int main(int argc, char* argv[]) {
	if(argc <= 1)
		usage_message(false);

	std::string first_arg(argv[1]);

	if(first_arg == "-h" || first_arg == "--help") 
		usage_message(false);

	evaluate_args(argv, argc);

	return 0;
}

std::string create_compile_string(std::string compiler){
	std::string temp = compiler + " -o " + file_name_stripped + " " + file_name + " && " + "./" + file_name_stripped;
	
	if(hide_file_always)
		temp = compiler + " -o ." + file_name_stripped + " " + file_name + " && " + "./." + file_name_stripped;
	
	return temp;
}

void error_message(std::string err_msg, int arg_count){	
	if(arg_count >= 0){
		std::cerr << "error on arg (" << arg_count << "): " <<  err_msg << std::endl;
		usage_message(true);	
	}
	else{
		std::cerr << "error: " <<  err_msg << std::endl;
		usage_message(true);	
	}
}

void view_cmd_stack(const std::map<std::string, std::string> stack){
	std::cout << "----------------------------------\n";
	std::cout << "flux_command_stack: \n";
	
	int longest = 0;
	for(auto items : stack){
		int curr = items.first.size();
		
		if(longest == 0){
			longest = curr;
		}
		else if(curr > longest){
			longest = curr;
		}
	}

	for(auto items : stack){
		std::string space(longest-items.first.size(), ' ');
		
		if(items.first.size() == longest){
			std::cout << items.first << " -> " << items.second << std::endl;
			continue;
		}
		std::cout << items.first << space << " -> " << items.second << std::endl;
	}

	size_t max_args_printable = 5;	
	if(new_max_given) max_args_printable = new_max_printable;

	size_t current_args_printed = 0;
	std::cout << "(max of 5||? arguments) arguments: " << std::endl;
	for(std::string args : arguments){
		++current_args_printed;
		std::string curr_arg = "arg " + std::to_string(current_args_printed);
		std::cout << curr_arg <<  " : " << args << std::endl;
		
		if(current_args_printed == max_args_printable)
			break;
	}
	std::cout << "----------------------------------\n" << std::endl;
}

void execute(std::string compile_string){
	std::map<std::string, std::string> stack;
	stack.insert({"compiler_str", compile_string});

	if(delete_always){
		std::string rm_cmd = "rm " + file_name_stripped;
		
		if(hide_file_always)
			rm_cmd = "rm ." + file_name_stripped;

		stack.insert({"deleter_str", rm_cmd});
	}
	if(redirect_file){
		std::string mv_cmd = "mv " + file_name_stripped + " " + new_file_location;
		
		if(hide_file_always)
			mv_cmd = "mv ." + file_name_stripped + " " + new_file_location;
		

		if(!delete_always){
			stack.insert({"redirector", mv_cmd});
		}

		else{
			std::cout << "warning: -nd (delete always) not detected; ignoring executable redirection\n\n";
		}
	}

	if(view_stack)
		view_cmd_stack(stack);

	for(auto items : stack){
		int sys_ret = system(items.second.c_str()); 

		if(sys_ret == COMPILER_ERR){
			exit(1);
		}
		else if(sys_ret == SIGINT){
			continue;
		}
	}
}

void differentiator(){
	if(file_type == "cpp" || file_type == "cxx" || file_type == "cc" || 
	   file_type == "c++" || file_type == "CPP" || file_type == "cp"){
		std::string gpp_string = create_compile_string("g++");

		if(arguments.size() > 0){
			for(std::string arg : arguments){
				gpp_string.append(" " + arg);
			}
			execute(gpp_string);
		}
		else{
			execute(gpp_string);
		}
	}
	else if(file_type == "c"){
		std::string gcc_string = create_compile_string("gcc");

		if(arguments.size() > 0){
			for(std::string arg : arguments){
				gcc_string.append(" " + arg);
			}
			execute(gcc_string);
		}
		else{
			execute(gcc_string);
		}
	}
	else{
		std::string err_msg = "unknown file type detected: " + file_type; 
		error_message(err_msg, -1);
	}
}

void evaluate_args(char* values[], int count){
	for(size_t i = 1; i < count; i++){
 		std::string elem(values[i]);

 		if(elem == " ")
 			error_message("file not given", -1);

 		if(elem.at(0) == '-' && !file_detected){
 			if(elem.size() == 1)
 				error_message("no preceding flag detected", i);
 			
 			if(i+1 == count)
 				error_message("please add a C/C++ program file", -1);

 			if(elem == "-nd"){
 				delete_always = false;
 				continue;
 			}
 			else if(elem == "-nh"){
 				hide_file_always = false;
 				continue;
 			}
 			else if(elem == "-vs"){
 				view_stack = true;
 				continue;
 			}
 			else if(elem == "-h"){
 				continue;
 			}
 			else if(elem == "-as"){
 				if(i+1 != count){
 					elem = values[i+1];
 					if((size_t) stoi(elem) > 5 && (size_t) stoi(elem) <= 100){
						new_max_printable = (size_t) values[i+1];
 						new_max_given = true;
 						i+=1;
 						continue;
 					}
 					else{
 						error_message("min: 6, max: 100", i+1);
 						continue;
 					}
 				}
 				else{
 					error_message("number not found; min: 6, max: 100", i);
 				}
 			}
 			else if(elem == "-d"){
 				if(i+1 != count){
 					elem = values[i+1];
 					size_t last_forwardslash = elem.rfind('/');
 					
 					if(elem.size() == 1 && elem == "."){
                    	new_file_location = elem;
 						redirect_file = true;
 						i+=1;
 						continue;
 					}
 					if(last_forwardslash > elem.size())
 						error_message("invalid path; must end with '/'", i);
 					
 					new_file_location = elem;
 					redirect_file = true;
 					i+=1;
 					continue;
 				}
 				else{
 					error_message("missing path for '-d' flag", i);
 				}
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
 					error_message("invalid file, file ends with '/'", i);
 				}

 				if(last_forwardslash > elem.size()){
 					file_name_stripped = elem.substr(0, last_dot_index);
 				}
 				else{
 					file_name_stripped = elem.substr(last_forwardslash+1, (last_dot_index-last_forwardslash)-1);
 				}	

 				file_name = elem;
 				file_type = elem.substr(last_dot_index+1, elem.size()-1);
 				file_detected = true;
 			}
 			else{
 				arguments.push_back(elem);
 			}

 			if(!file_detected && i+1 == count){
 				error_message("please add a C/C++ program file", -1);
 			}
 		}
	}

	if(!file_detected)
 		error_message("please add a C/C++ program file", -1);

	differentiator();
}
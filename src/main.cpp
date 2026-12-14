#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

namespace {
void help(const char* p) {
  std::cout << "Light TTS 0.2.0\nUsage: " << p << " [options] TEXT\n\n"
    << "Backend options:\n"
    << "  --backend NAME   espeak (default) or sherpa\n"
    << "  --voice VOICE    eSpeak voice (default: en)\n"
    << "  --model FILE     Piper/VITS ONNX model for sherpa\n"
    << "  --tokens FILE    tokens.txt for sherpa\n"
    << "  --lexicon FILE   lexicon file for sherpa (optional)\n"
    << "  --sid NUMBER     speaker ID for sherpa (default: 0)\n"
    << "Common options:\n"
    << "  --output FILE    WAV output (default: speech.wav)\n"
    << "  --speed WPM      eSpeak speed, 80..450 (default: 165)\n"
    << "  --pitch VALUE    eSpeak pitch, 0..99 (default: 50)\n"
    << "  -h, --help       Show this help\n\n"
    << "Sherpa requires sherpa-onnx-offline-tts and a compatible ONNX model.\n";
}
bool integer(const std::string& s, int lo, int hi) {
  if (s.empty()) return false;
  char* end=nullptr; errno=0; long n=strtol(s.c_str(),&end,10);
  return errno==0 && end!=s.c_str() && *end=='\\0' && n>=lo && n<=hi;
}
int run(const std::vector<std::string>& args) {
  std::vector<char*> av; av.reserve(args.size()+1);
  for (const auto& a:args) av.push_back(const_cast<char*>(a.c_str()));
  av.push_back(nullptr);
  pid_t pid=fork();
  if(pid<0){std::cerr<<"light-tts: fork failed: "<<strerror(errno)<<"\n";return 1;}
  if(pid==0){execvp(av[0],av.data()); std::cerr<<"light-tts: cannot launch "<<args[0]<<": "<<strerror(errno)<<"\n";_exit(errno==ENOENT?127:126);}
  int status=0;
  while(waitpid(pid,&status,0)<0){if(errno==EINTR)continue;std::cerr<<"light-tts: waitpid failed\n";return 1;}
  if(WIFEXITED(status))return WEXITSTATUS(status);
  return 1;
}
}
int main(int argc,char** argv){
  std::string backend="espeak",voice="en",output="speech.wav",speed="165",pitch="50";
  std::string model,tokens,lexicon,sid="0"; std::vector<std::string> words;
  for(int i=1;i<argc;++i){
    std::string a=argv[i];
    if(a=="-h"||a=="--help"){help(argv[0]);return 0;}
    if(a=="--backend"||a=="--voice"||a=="--output"||a=="--speed"||a=="--pitch"||
       a=="--model"||a=="--tokens"||a=="--lexicon"||a=="--sid"){
      if(i+1>=argc){std::cerr<<"light-tts: missing value after "<<a<<"\n";return 2;}
      std::string v=argv[++i];
      if(a=="--backend")backend=v; else if(a=="--voice")voice=v; else if(a=="--output")output=v;
      else if(a=="--model")model=v; else if(a=="--tokens")tokens=v; else if(a=="--lexicon")lexicon=v; else if(a=="--sid"){if(!integer(v,0,100000)){std::cerr<<"light-tts: invalid speaker ID\n";return 2;}sid=v;}
      else if(a=="--speed"){if(!integer(v,80,450)){std::cerr<<"light-tts: speed must be 80..450\n";return 2;}speed=v;}
      else {if(!integer(v,0,99)){std::cerr<<"light-tts: pitch must be 0..99\n";return 2;}pitch=v;}
      continue;
    }
    if(!a.empty()&&a[0]=='-'){std::cerr<<"light-tts: unknown option "<<a<<"\n";return 2;}
    words.push_back(a);
  }
  if(words.empty()){std::cerr<<"light-tts: no text provided. Use --help.\n";return 2;}
  std::string text; for(const auto& w:words){if(!text.empty())text+=' ';text+=w;}
  if(backend=="espeak"){
    return run({"espeak-ng","-v",voice,"-s",speed,"-p",pitch,"-w",output,text});
  }
  if(backend=="sherpa"){
    if(model.empty()||tokens.empty()){std::cerr<<"light-tts: sherpa requires --model and --tokens\n";return 2;}
    std::vector<std::string> cmd={"sherpa-onnx-offline-tts","--vits-model="+model,"--vits-tokens="+tokens,"--sid="+sid,"--output-filename="+output};
    if(!lexicon.empty())cmd.push_back("--vits-lexicon="+lexicon);
    cmd.push_back(text);
    return run(cmd);
  }
  std::cerr<<"light-tts: backend must be 'espeak' or 'sherpa'\n";return 2;
}

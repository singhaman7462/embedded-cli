// put function declarations here:
void processCommand(String tokens[]);
void handleBufferOverflow();
void tokenize(String);

// Global Variables
String userInput = "";
const char BACKSPACE_KEY = 127;
const size_t MAX_COMMAND_LENGTH = 64;
const size_t MAX_TOKENS = 10;
String tokens[MAX_TOKENS];
size_t tokenCount = 0;

void setup()
{
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Embedded CLI v1.0");
  Serial.println("Type 'help' to see available commands.");
  Serial.print("CLI> ");
}

void loop()
{
  // put your main code here, to run repeatedly:

  /*
  Enter on Wokwi is 10 while Enter on VS Code is 13. Backspace on VS Code is 127
  Moreover VS code doesn't even need ENTER to send data
   from terminal to the ESP32, As soon as you press the key on VS Code
  It is automatically sent to the ESP32
  */
  int countInBuffer = Serial.available();

  if (countInBuffer > 0)
  {
    for (int i = 0; i < countInBuffer; i++)
    {
      char currentCharacter = Serial.read();
      if (currentCharacter != '\r' && currentCharacter != '\n')
      {
        if (currentCharacter == BACKSPACE_KEY)
        {
          if (!userInput.isEmpty())
          {
            int lastIndex = userInput.length() - 1;
            // Buffer Handling for the Backspace
            userInput.remove(lastIndex);
            // Echo Handling for the Backspace
            Serial.print('\b');
            Serial.print(' ');
            Serial.print('\b');
          }
        }
        else
        {
          if (userInput.length() == MAX_COMMAND_LENGTH)
          {
            handleBufferOverflow();
            userInput = "";
          }
          else
          {
            userInput += currentCharacter;
            Serial.print(currentCharacter); //  handling the echo of each character
          }
        }
      }
      else
      {
        Serial.println(); // To print the result from a new line
        tokenize(userInput);
        processCommand(tokens);
        userInput = "";
        Serial.print("\nCLI> ");
      }
    }
  }

  // delay(5000); // this speeds up the simulation // Not needed after we use the Carriage return Condition
}

void tokenize(String command)
{
  // Serial.print("Command :" );
  // Serial.println(command); // debugging to check the echo command

  tokenCount = 0;
  String currentString = "";
  for (int i = 0; i < command.length(); i++)
  {
    char currentCharacter = command[i];
    if (currentCharacter != ' ')
    {
      currentString += currentCharacter;
    }
    else
    {
      if (currentString != "")
      {
        tokens[tokenCount++] = currentString;
      }

      currentString = "";
    }
  }

  // Entering the last string to tokens if it exists
   if (currentString != ""){
       tokens[tokenCount++] = currentString;
   }
   
  // Serial.println(tokenCount);           // Debugging how many tokens are there

  // Checking all the tokens for Debugging
  //  for(int i=0;i<=tokenCount;i++){
  //    Serial.println(tokens[i]);
  //  }

  // Checking to know what happens when an empty command is given
  //  Serial.println(tokenCount+1);
  //  Serial.println(tokens[0].length());
}

void processCommand(String tokens[])
{
  if (tokenCount < 1)
  {
    return;
  }
  String command = tokens[0];
  if (command == "help")
  {
    Serial.println("Available Commands: ");
    Serial.println("help");
    Serial.println("version");
    Serial.println("echo");
  }
  else if (command == "version")
  {
    Serial.println("1.0.0");
  }
  else if (command == "echo")
  {
    // Serial.println(tokenCount); // To check the total tokens in case of echo
    for (int i = 1; i < tokenCount; i++)
    {
      Serial.print(tokens[i]);
      Serial.print(" ");
    }
    Serial.println();
  }
  else
  {
    Serial.println("Unknown Command");
  }
}

void handleBufferOverflow()
{
  Serial.println();
  Serial.println("Error : Maximum command length exceeded");
  Serial.print("\nCLI> ");
}
#include <iostream>
#include <string>
#include <iomanip> 
#include "clsUtil.h";
#include "clsInputValidate.h";
#include "clsBankClient.h";
#include "clsMainScreen.h";
#include "clsLoginScreen.h"

using namespace std;


int main() {

	while (true) {
		clsLoginScreen::ShowLoginScreen();
	}
	

	return 0;
}
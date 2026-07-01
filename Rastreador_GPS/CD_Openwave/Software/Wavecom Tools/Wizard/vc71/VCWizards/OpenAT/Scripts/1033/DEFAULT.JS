
function OnFinish(selProj, selObj)
{
	var fso, strPathSRC, bTest, strTemp;
	var i, strFic;
	var sFic, Fic;
	var Shell = new ActiveXObject('WScript.Shell');
	var TheEnviron = Shell.Environment("SYSTEM");
	
	try
	{
		// Retrieve project name & path
		var strProjectPath = wizard.FindSymbol('PROJECT_PATH');
		var strProjectName = wizard.FindSymbol('PROJECT_NAME');
		
		// Retrieve WMATHOME_DOS environment var
		var WmAtHomeRoot = TheEnviron ( "WMATHOME_DOS" );
		
		// Execute command
		var CmdDone = Shell.Exec ( WmAtHomeRoot + "\\TgtGen\\WmGen\\WmWizard.exe -e vc71 -p " + strProjectPath + " -n " + strProjectName );
		
		// Quit environment
		dte.Quit();
/*
		selProj = CreateCustomProject(strProjectName, strProjectPath);
		AddConfig(selProj, strProjectName);
		AddFilters(selProj);

	///////////////////
		var strChoix = wizard.FindSymbol('SELECTION');
		if (strChoix=="OATChoix1" || strChoix=="OATChoix2") {
			strPathSRC = wizard.FindSymbol('PATH_OAT');
			
			//On build le path et on copie les fics 
			bTest = fso.FolderExists(strPathSRC+"\\inc");
			if (bTest) { 
				fso.CreateFolder(strProjectPath+"\\inc");
				fso.CopyFile(strPathSRC+"\\inc\\*.h" , strProjectPath+"\\inc\\", true);
				
				SFic= fso.GetFolder(strProjectPath+"\\inc\\");
				Fic = new Enumerator(SFic.Files);
				for (i = 0; !Fic.atEnd(); Fic.moveNext()) {
					strFic = Fic.item() + "";
					AddFileToProject(strFic, selProj, false);
				}
				//AddFileToProject(strProjectPath+"\\inc\\*.h", selProj, false);
			}
 			bTest = fso.FolderExists(strPathSRC+"\\src");
			if (bTest) { 
				fso.CreateFolder(strProjectPath+"\\src");
				fso.CopyFile(strPathSRC+"\\src\\*.c" , strProjectPath+"\\src\\", true);

				SFic= fso.GetFolder(strProjectPath+"\\src\\");
				Fic = new Enumerator(SFic.Files);
				for (i = 0; !Fic.atEnd(); Fic.moveNext()) {
					strFic = Fic.item() + "";
					AddFileToProject(strFic, selProj, false);
				}
				//AddFileToProject(strProjectPath+"\\src\\*.c", selProj, false);
			}
			// On copie le fic txt si on en trouve un 
			var bTestTXT;
			SFic= fso.GetFolder(strPathSRC+"\\");
			Fic = new Enumerator(SFic.Files);
			for (i = 0; !Fic.atEnd(); Fic.moveNext()) {
				strFic = Fic.item() + "";
				if (strFic.indexOf(".txt")>0) {
					fso.CopyFile(strFic , strProjectPath+"\\", true);
					AddFileToProject(strFic, selProj, false);
				}
			}			
		}
		
	///////////////////
		if (strChoix=="ADLChoix1" || strChoix=="ADLChoix2") {
			strPathSRC = wizard.FindSymbol('PATH_ADL');
			
			//On build le path et on copie les fics 
			bTest = fso.FolderExists(strPathSRC+"\\inc");
			if (bTest) { 
				fso.CreateFolder(strProjectPath+"\\inc");
				fso.CopyFile(strPathSRC+"\\inc\\*.h" , strProjectPath+"\\inc\\", true);
						
				SFic= fso.GetFolder(strProjectPath+"\\inc\\");
				Fic = new Enumerator(SFic.Files);
				for (i = 0; !Fic.atEnd(); Fic.moveNext()) {
					strFic = Fic.item() + "";
					AddFileToProject(strFic, selProj, false);
				}
				//AddFileToProject(strProjectPath+"\\inc\\*.h", selProj, false);
			}
			bTest = fso.FolderExists(strPathSRC+"\\src");
			if (bTest) { 
				fso.CreateFolder(strProjectPath+"\\src");
				fso.CopyFile(strPathSRC+"\\src\\*.c" , strProjectPath+"\\src\\", true);
							
				SFic= fso.GetFolder(strProjectPath+"\\src\\");
				Fic = new Enumerator(SFic.Files);
				for (i = 0; !Fic.atEnd(); Fic.moveNext()) {
					strFic = Fic.item() + "";
					AddFileToProject(strFic, selProj, false);
				}
				//AddFileToProject(strProjectPath+"\\src\\*.c", selProj, false);
			}
			// On copie le fic txt si on en trouve un 
			var bTestTXT;
			SFic= fso.GetFolder(strPathSRC+"\\");
			Fic = new Enumerator(SFic.Files);
			for (i = 0; !Fic.atEnd(); Fic.moveNext()) {
				strFic = Fic.item() + "";
				if (strFic.indexOf(".txt")>0) {
					fso.CopyFile(strFic , strProjectPath+"\\", true);
					AddFileToProject(strFic, selProj, false);
				}
			}			
		}
	///////////////////
		// On add les fic ki sont ds WmHeader et ds ADL\Header
		var strATHome = wizard.FindSymbol('WMATHOME_DOS');
		SFic= fso.GetFolder(strATHome+"\\TgtGen\\WmHeader\\");
		Fic = new Enumerator(SFic.Files);
		for (i = 0; !Fic.atEnd(); Fic.moveNext()) {
				strFic = Fic.item() + "";
				AddFileToProject(strFic, selProj, false);
		}
		//AddFileToProject(strATHome+"\\TgtGen\\WmHeader\\*.h", selProj, false)
		if (strChoix=="ADLChoix1" || strChoix=="ADLChoix2" || strChoix=="ADLChoix3") {
			SFic= fso.GetFolder(strATHome+"\\TgtGen\\Adl\\Headers\\");
			Fic = new Enumerator(SFic.Files);
			for (i = 0; !Fic.atEnd(); Fic.moveNext()) {
				strFic = Fic.item() + "";
				AddFileToProject(strFic, selProj, false);
			}
			//AddFileToProject(strATHome+"\\TgtGen\\Adl\\Header\\*.h", selProj, false)
		}
	//////////////////	
		var InfFile = CreateCustomInfFile();
		AddFilesToCustomProj(selProj, strProjectName, strProjectPath, InfFile);
		PchSettings(selProj);
		InfFile.Delete();

		selProj.Object.Save();
*/
	}
	catch(e)
	{
		if (e.description.length != 0)
			SetErrorInfo(e);
		return e.number
	}
}

function CreateCustomProject(strProjectName, strProjectPath)
{
	try
	{
		var strProjTemplatePath = wizard.FindSymbol('PROJECT_TEMPLATE_PATH');
		var strProjTemplate = '';
		strProjTemplate = strProjTemplatePath + '\\default.vcproj';

		var Solution = dte.Solution;
		var strSolutionName = "";
		if (wizard.FindSymbol("CLOSE_SOLUTION"))
		{
			Solution.Close();
			strSolutionName = wizard.FindSymbol("VS_SOLUTION_NAME");
			if (strSolutionName.length)
			{
				var strSolutionPath = strProjectPath.substr(0, strProjectPath.length - strProjectName.length);
				Solution.Create(strSolutionPath, strSolutionName);
			}
		}

		var strProjectNameWithExt = '';
		strProjectNameWithExt = strProjectName + '.vcproj';

		var oTarget = wizard.FindSymbol("TARGET");
		var prj;
		if (wizard.FindSymbol("WIZARD_TYPE") == vsWizardAddSubProject)  // vsWizardAddSubProject
		{
			var prjItem = oTarget.AddFromTemplate(strProjTemplate, strProjectNameWithExt);
			prj = prjItem.SubProject;
		}
		else
		{
			prj = oTarget.AddFromTemplate(strProjTemplate, strProjectPath, strProjectNameWithExt);
		}
		return prj;
	}
	catch(e)
	{
		throw e;
	}
}

function AddFilters(proj)
{
	try
	{
		// Add the folders to your project
		var strSrcFilter = wizard.FindSymbol('SOURCE_FILTER');
		var group = proj.Object.AddFilter('Source Files');
		group.Filter = strSrcFilter;
		
		/// ABE
		var strSrcFilter = wizard.FindSymbol('HEADER_FILTER');
		var group = proj.Object.AddFilter('Header Files');
		group.Filter = strSrcFilter;

		var strResFilter = "";
		group = proj.Object.AddFilter('Resource Files');
		group.Filter = strResFilter;
	}
	catch(e)
	{
		throw e;
	}
}

function AddConfig(proj, strProjectName)
{	
	try
	{
		var strProjectPath = wizard.FindSymbol('PROJECT_PATH');
		var strATHome = wizard.FindSymbol('WMATHOME_DOS');
		var strChoix = wizard.FindSymbol('SELECTION');
	
		// En mode DEBUG
		var config = proj.Object.Configurations('Debug');
		config.IntermediateDirectory = 'Debug';
		config.OutputDirectory = 'Debug';
		//Use MFC in shared DLL	
		config.useOfMfc = useOfMfc.useMfcDynamic;

		var CLTool = config.Tools('VCCLCompilerTool');	// Compiler settings
		CLTool.PreprocessorDefinitions += "WIN32;_DEBUG;_WINDOWS;__REMOTETASKS__";
		CLTool.AdditionalIncludeDirectories += strATHome + "/TgtGen/WmHeader";
		CLTool.AdditionalIncludeDirectories += ";./inc";
		if (strChoix=="ADLChoix1" || strChoix=="ADLChoix2" || strChoix=="ADLChoix3") {
			CLTool.AdditionalIncludeDirectories += "," + strATHome + "/TgtGen/Adl/Headers";
		}
		CLTool.RuntimeLibrary = rtMultiThreadedDebugDLL;
		CLTool.DebugInformationFormat = debugEditAndContinue;
		CLTool.WarningLevel = warningLevel_3;
		CLTool.Optimization = optimizeDisabled;
		CLTool.BasicRuntimeChecks  = runtimeBasicCheckAll;
		CLTool.AssemblerListingLocation = ".\\Debug/";
		CLTool.ObjectFile = ".\\Debug/";
		CLTool.ProgramDataBaseFileName = ".\\Debug/";
		CLTool.PrecompiledHeaderFile = ".\\Debug/$(ProjectName).pch";
		CLTool.CompileAs = compileAsDefault;

		var LinkTool = config.Tools('VCLinkerTool');	// Linker settings
		LinkTool.AdditionalDependencies += "libconnectselima.lib RTE_Gateway.lib paramdlg.obj remotedefs.obj rte_maindlg.obj rte_main.obj rte_main.res ";
		LinkTool.AdditionalDependencies += "objclient.obj rtkinitlib.lib selimaobjectthread.obj CRegTime.obj Registry.obj Blowfish.obj";
		var strOpenATLib = wizard.FindSymbol('WMOPENAT');
		LinkTool.AdditionalDependencies += strOpenATLib;
		if (strChoix=="ADLChoix1" || strChoix=="ADLChoix2" || strChoix=="ADLChoix3") {
			var strADLLib = wizard.FindSymbol('WMADL');
			LinkTool.AdditionalDependencies += strADLLib;

		}
		LinkTool.AdditionalLibraryDirectories += strATHome + "\\TgtGen\\Rte_lib\\vc7";
		LinkTool.LinkIncremental = linkIncrementalYes;
		LinkTool.SuppressStartupBanner = true;
		LinkTool.GenerateDebugInformation = true;
		LinkTool.ProgramDatabaseFile = ".\\Debug/$(ProjectName).pdb";
		LinkTool.SubSystem = subSystemWindows;
				

		// En mode RELEASE
		config = proj.Object.Configurations('Release');
		config.IntermediateDirectory = 'Release';
		config.OutputDirectory = 'Release';
		//Use MFC in shared DLL	
		config.useOfMfc = useOfMfc.useMfcDynamic;		

		var CLTool = config.Tools('VCCLCompilerTool');	// Compiler settings
		CLTool.PreprocessorDefinitions += "WIN32;_DEBUG;_WINDOWS;__REMOTETASKS__";
		CLTool.AdditionalIncludeDirectories += strATHome + "/TgtGen/WmHeader";
		CLTool.AdditionalIncludeDirectories += ";./inc";
		//CLTool.AdditionalIncludeDirectories += strProjectPath + "\\inc";
		if (strChoix=="ADLChoix1" || strChoix=="ADLChoix2" || strChoix=="ADLChoix3") {
			CLTool.AdditionalIncludeDirectories += "," + strATHome + "/TgtGen/Adl/Headers";
		}
		CLTool.RuntimeLibrary = rtMultiThreadedDebugDLL;
		CLTool.DebugInformationFormat = debugEditAndContinue;
		CLTool.WarningLevel = warningLevel_3;
		CLTool.Optimization = optimizeDisabled;
		CLTool.BasicRuntimeChecks  = runtimeBasicCheckAll;
		CLTool.AssemblerListingLocation = ".\\Debug/";
		CLTool.ObjectFile = ".\\Debug/";
		CLTool.ProgramDataBaseFileName = ".\\Debug/";
		CLTool.PrecompiledHeaderFile = ".\\Debug/$(ProjectName).pch";
		CLTool.CompileAs = compileAsDefault;


		var LinkTool = config.Tools('VCLinkerTool');	// Linker settings
		LinkTool.AdditionalDependencies += "libconnectselima.lib RTE_Gateway.lib paramdlg.obj remotedefs.obj rte_maindlg.obj rte_main.obj rte_main.res ";
		LinkTool.AdditionalDependencies += "objclient.obj rtkinitlib.lib selimaobjectthread.obj CRegTime.obj Registry.obj Blowfish.obj";
		var strOpenATLib = wizard.FindSymbol('WMOPENAT');
		LinkTool.AdditionalDependencies += strOpenATLib;
		if (strChoix=="ADLChoix1" || strChoix=="ADLChoix2" || strChoix=="ADLChoix3"){
			var strADLLib = wizard.FindSymbol('WMADL');
			LinkTool.AdditionalDependencies += strADLLib;
		}
		LinkTool.AdditionalLibraryDirectories += strATHome + "\\TgtGen\\Rte_lib\\vc7";
		LinkTool.LinkIncremental = linkIncrementalYes;
		LinkTool.SuppressStartupBanner = true;
		LinkTool.GenerateDebugInformation = true;
		LinkTool.ProgramDatabaseFile = ".\\Debug/$(ProjectName).pdb";
		LinkTool.SubSystem = subSystemWindows;
		
	}
	catch(e)
	{
		throw e;
	}
}

function PchSettings(proj)
{
	// TODO: specify pch settings
}

function DelFile(fso, strWizTempFile)
{
	try
	{
		if (fso.FileExists(strWizTempFile))
		{
			var tmpFile = fso.GetFile(strWizTempFile);
			tmpFile.Delete();
		}
	}
	catch(e)
	{
		throw e;
	}
}

function CreateCustomInfFile()
{
	try
	{
		var fso, TemplatesFolder, TemplateFiles, strTemplate;
		fso = new ActiveXObject('Scripting.FileSystemObject');

		var TemporaryFolder = 2;
		var tfolder = fso.GetSpecialFolder(TemporaryFolder);
		var strTempFolder = tfolder.Drive + '\\' + tfolder.Name;

		var strWizTempFile = strTempFolder + "\\" + fso.GetTempName();

		var strTemplatePath = wizard.FindSymbol('TEMPLATES_PATH');
		var strInfFile = strTemplatePath + '\\Templates.inf';
		wizard.RenderTemplate(strInfFile, strWizTempFile);

		var WizTempFile = fso.GetFile(strWizTempFile);
		return WizTempFile;
	}
	catch(e)
	{
		throw e;
	}
}

function GetTargetName(strName, strProjectName)
{
	try
	{
		// TODO: set the name of the rendered file based on the template filename
		var strTarget = strName;

		if (strName == 'readme.txt')
			strTarget = 'ReadMe.txt';

		if (strName == 'sample.txt')
			strTarget = 'Sample.txt';

		return strTarget; 
	}
	catch(e)
	{
		throw e;
	}
}

function AddFilesToCustomProj(proj, strProjectName, strProjectPath, InfFile)
{
	try
	{
		var projItems = proj.ProjectItems

		var strTemplatePath = wizard.FindSymbol('TEMPLATES_PATH');

		var strTpl = '';
		var strName = '';

		var strTextStream = InfFile.OpenAsTextStream(1, -2);
		while (!strTextStream.AtEndOfStream)
		{
			strTpl = strTextStream.ReadLine();
			if (strTpl != '')
			{
				strName = strTpl;
				var strTarget = GetTargetName(strName, strProjectName);
				var strTemplate = strTemplatePath + '\\' + strTpl;
				var strFile = strProjectPath + '\\' + strTarget;

				var bCopyOnly = false;  //"true" will only copy the file from strTemplate to strTarget without rendering/adding to the project
				var strExt = strName.substr(strName.lastIndexOf("."));
				if(strExt==".bmp" || strExt==".ico" || strExt==".gif" || strExt==".rtf" || strExt==".css")
					bCopyOnly = true;
				wizard.RenderTemplate(strTemplate, strFile, bCopyOnly);
				proj.Object.AddFile(strFile);
			}
		}
		strTextStream.Close();
	}
	catch(e)
	{
		throw e;
	}
}

// This is just a tryout for the next chapter

// Declaring the type adjective
mpc_parser_t* adj = mpc_or(4,
		mpc_sym("wow"),
		mpc_sym("many"),
		mpc_sym("so"),
		mpc_sym("such")
	);

// Declaring the noun type
mpc_parser_t* noun = mpc_or(5,
		mpc_sym("lisp");
		mpc_sym("language");
		mpc_sym("c");
		mpc_sym("book");
		mpc_sym("build");
	);

// Now we got to create the rules under which this language operates
// A Phrase is an adj followed by a noun
// A doge is zeor or more Phrases
mpc_parser_t* phrase = mpc_and(2, mpcf_strfold, adj, noun, free);
mpc_parser_t* doge = mpc_many(mpcf_strfold, phrase);

// From what we saw, this is a complex way to do it, we might
// create our own Parser later on, but for now mpc provides a better
// way to do this

mpc_parser_t* Adjective = mpc_new("adjective");
mpc_parser_t* Noun = mpc_new("noun");
mpc_parser_t* Phrase = mpc_new("phrase");
› Write down some more examples of strings the Doge language contains.
› Why are there back slashes \ in front of the quote marks " in the grammar?
› Why are there back slashes \ at the end of the line in the grammar?
› Describe textually a grammar for decimal numbers such as 0.01 or 52.221.
› Describe textually a grammar for web URLs such as http://www.buildyourownlisp.com.
› Describe textually a grammar for simple English sentences such as the cat sat on the mat.
› Describe more formally the above grammars. Use |, *, or any symbols of your own invention.
› If you are familiar with JSON, textually describe a grammar for it.
mpc_parser_t* Doge = mpc_new("doge");
mpc_parser_t* Number = mpc_new("number");
mpc_parser_t* URL = mpc_new("url");

// What we did here was just declaring new mpc types
// Using this now, and regex we'll initiate the rules of our lang

mpca_lang(MPCA_LANG_DEFAULT, 
	" url : \"http\" 's'? \"://www.\" .+ '.' .+; "
	" number : [0-9]+ ('.' [0-9]+)?; "
	" adjective : \"wow\" | \"many\" | \"such\" | \"so\"; "
	" noun : \"lisp\" | \"language\" | \"c\" | \"build\" | \"book\"; "
	" phrase : <adjective> <noun>; "
	" doge : <phrase>* ;",
	URL, Number, Adjective, Noun, Phrase, Doge, NULL);

// Some parsing will happen after this then we'll clean things up like this

mpc_cleanup(4, Adjective, Noun, Phrase, Doge);


// Let's do an example for a simple English sentence
// Let it be: The cat sat on the mat

mpc_parser_t* Adjective = mpc_new("adj");
mpc_parser_t* Noun = mpc_new("noun");
mpc_parser_t* Verb = mpc_new("verb");
mpc_parser_t* Subject = mpc_new("subject");
mpc_parser_t* Complement = mpc_new("complement");

// You see where this is going, it is just pure English
// What we're going to include for each type is some words from the English// dictionary and some conjuctions to make the phrase look real
// Then after having a phrase and few punctuations we'll have a whole 
// paragraph.
// Easy right?


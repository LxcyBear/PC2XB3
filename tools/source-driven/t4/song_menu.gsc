
// PC2XB3: the music player's PC menu, drawn by script on the console. RT and LT choose, Use picks (button icons by binding); the last entry closes.
console_song_menu( menu )
{
	names = []; answers = [];
//ROWS
	while( self UseButtonPressed() )
		wait 0.05;
	self DisableWeapons();
	lines = [];
	back = newClientHudElem( self ); back.alignX = "center"; back.horzAlign = "center"; back.x = 0; back.y = 88; back.sort = -1; back.alpha = 0.65;
	back setShader( "black", 340, 52 + names.size * 20 );
	title = newClientHudElem( self ); title.alignX = "center"; title.horzAlign = "center"; title.x = 0; title.y = 100; title.fontScale = 1.6; title.alpha = 1;
	title setText( "[{+attack}] / [{+speed_throw}] choose,  [{+activate}] select" );
	for( i = 0; i < names.size; i++ )
	{
		lines[i] = newClientHudElem( self ); lines[i].alignX = "center"; lines[i].horzAlign = "center"; lines[i].x = 0; lines[i].y = 130 + i * 20; lines[i].fontScale = 1.4; lines[i].alpha = 1;
		lines[i] setText( names[i] );
	}
	pick = 0;
	while( 1 )
	{
		for( i = 0; i < lines.size; i++ )
		{
			if( i == pick )
				lines[i].color = ( 1, 0.8, 0 );
			else
				lines[i].color = ( 1, 1, 1 );
		}
		if( self AttackButtonPressed() )
		{
			pick++;
			if( pick >= names.size )
				pick = 0;
			wait 0.2;
			continue;
		}
		if( self AdsButtonPressed() )
		{
			pick--;
			if( pick < 0 )
				pick = names.size - 1;
			wait 0.2;
			continue;
		}
		if( self UseButtonPressed() )
			break;
		wait 0.05;
	}
	back destroy();
	title destroy();
	for( i = 0; i < lines.size; i++ )
		lines[i] destroy();
	self EnableWeapons();
	self notify( "menuresponse", menu, answers[pick] );
}

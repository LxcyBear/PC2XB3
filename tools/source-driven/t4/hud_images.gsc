
// PC2XB3: images the map's HUD menu draws on PC. The console keeps its own HUD menus, so script draws them.
pc2xb3_hud_images()
{
	for( ;; )
	{
		players = get_players();
		for( i = 0; i < players.size; i++ )
		{
			if( !isDefined( players[i].pc2xb3_hud ) )
			{
				players[i].pc2xb3_hud = true;
				players[i] thread pc2xb3_hud_player();
			}
		}
		wait 1;
	}
}

pc2xb3_hud_player()
{
	self endon( "disconnect" );
	e = [];
//ITEMS
	for( ;; )
	{
		show = isAlive( self ) && self.sessionstate == "playing" && !isDefined( self.revivetrigger );
		if( ( isDefined( level.intermission ) && level.intermission ) || ( isDefined( self.intermission ) && self.intermission ) )
			show = false;
		for( i = 0; i < e.size; i++ )
		{
			a = 0;
			if( show )
				a = e[i].pc2xb3_alpha;
			if( e[i].alpha != a )
				e[i].alpha = a;
		}
		wait 0.1;
	}
}

pc2xb3_hud_image( shader, x, y, w, h, horz, vert, alpha )
{
	e = NewClientHudElem( self );
	e.horzAlign = horz;
	e.vertAlign = vert;
	e.alignX = "left";
	e.alignY = "top";
	e.x = x;
	e.y = y;
	e.sort = -5;
	e.foreground = false;
	e.hidewheninmenu = true;
	e.pc2xb3_alpha = alpha;
	e.alpha = alpha;
	e SetShader( shader, w, h );
	return e;
}

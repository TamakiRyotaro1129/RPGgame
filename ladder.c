for(int j = 0; j < 60; j++, dst.y += WALL_H) {
		dst.x = 0;
		for(int i = 0; i < 70; i++, dst.x += WALL_W) {
			if(mapss[j][i] == 1) {
				src.w = WALL_W;
				printf("a ");
				SDL_BlitSurface(img, &src,map, &dst);
			}
			else if(mapss[j][i] == 2) {
				//src.w = 0;
				printf("b ");
				dst_ladder.x = dst.x + 5;
				dst_ladder.y = dst.y;
				SDL_BlitSurface(img_ladder, &src_ladder,map, &dst_ladder);
			}
			else {
				src.w = 0;
				printf("  ");
			}
			src.y = 0;
			if(j > 48) {
				src.w = 50;
				SDL_BlitSurface(img, &src,map, &dst);
			}
			if(i > 60) {
				src.w = 50;
				SDL_BlitSurface(img, &src,map, &dst);
			}
			
			
			/*SDL_BlitSurface(img, &src,map, &dst);*/
			
		}
				printf("\n");
		
	}
